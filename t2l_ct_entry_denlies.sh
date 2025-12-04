#!/usr/bin/env bash

# =======================================================
# ct_entry 头文件打包脚本（本地 .h 展开 + 依赖检测：包含标准库与第三方）
#
# 生成的 Markdown 顺序为：
#   1) 目录结构（仅展示被实际引用到的本地 .h，相对路径分组）
#   2) 依赖清单（**包含 C++ 标准库如 <string>/<vector>/<cstdio> 等，以及第三方库**；仅列名与版本，不展开源码）
#   3) 头文件源码（逐个粘贴所有本地 .h 的完整代码）
#
# 关键修复点（确保能检测到 <string> 等标准库）：
#   - 新增“全仓库扫描”默认开启（SCAN_ALL_SOURCES=1），对所有源文件进行一次独立的 #include 抽取，
#     直接记录外部依赖（不依赖是否能解析为本地 .h）
#   - 扩展正则：容忍前后空白、尾随注释、制表符、Windows 换行等
#   - 双通道采集依赖：
#       A) 递归解析入口（ct_entry.cc 等）时，未能解析为本地的均记为外部依赖
#       B) 全仓库扫描时，对所有 #include <...> / "..." 逐行抽取并记录为依赖（解析为本地成功的 .h 仍会被当作本地头处理）
# =======================================================

set -euo pipefail

# ---------- 基本配置 ----------
OUTPUT_FILE="${1:-ct_entry_头文件合集.md}"
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
CWD="$(pwd)"
SCAN_ALL_SOURCES="${SCAN_ALL_SOURCES:-1}"   # 默认开启全仓库扫描，保证能捕获 <string> 等

# 日志（写 STDERR，不污染 Markdown）
RED='\033[0;31m'; GREEN='\033[0;32m'; YELLOW='\033[1;33m'; BLUE='\033[0;34m'; NC='\033[0m'
log_info()    { >&2 echo -e "${BLUE}[INFO]${NC} $1"; }
log_warn()    { >&2 echo -e "${YELLOW}[WARN]${NC} $1"; }
log_error()   { >&2 echo -e "${RED}[ERROR]${NC} $1"; }
log_ok()      { >&2 echo -e "${GREEN}[OK]${NC} $1"; }

# ---------- 搜索路径构建（用于本地 .h 解析） ----------
add_if_dir() { [[ -d "$1" ]] && INCLUDE_SEARCH_DIRS+=("$1"); }

_default_xc_root="$SCRIPT_DIR/../Galaxsim/include/frontend"
if [[ -d "$_default_xc_root" ]]; then
  XC_FRONTEND_ROOT_DEFAULT="$(cd "$_default_xc_root" && pwd)"
elif [[ -d "$CWD/../Galaxsim/include/frontend" ]]; then
  XC_FRONTEND_ROOT_DEFAULT="$(cd "$CWD/../Galaxsim/include/frontend" && pwd)"
else
  XC_FRONTEND_ROOT_DEFAULT=""
fi
XC_FRONTEND_ROOT="${XC_FRONTEND_ROOT:-${XC_FRONTEND_ROOT_DEFAULT}}"

declare -a INCLUDE_SEARCH_DIRS=()
add_if_dir "$CWD"
add_if_dir "$SCRIPT_DIR"
add_if_dir "$SCRIPT_DIR/.."

if [[ -n "${XC_FRONTEND_ROOT:-}" && -d "$XC_FRONTEND_ROOT" ]]; then
  add_if_dir "$XC_FRONTEND_ROOT"
  add_if_dir "$XC_FRONTEND_ROOT/ast"
  add_if_dir "$XC_FRONTEND_ROOT/ast/node"
  add_if_dir "$XC_FRONTEND_ROOT/ast/api"
  log_info "XC_FRONTEND_ROOT = $XC_FRONTEND_ROOT"
else
  log_warn "未检测到 XC 前端根目录；如需解析 ast/node/*.h，请设置 XC_FRONTEND_ROOT"
fi

if [[ -n "${EXTRA_INCLUDE_DIRS:-}" ]]; then
  IFS=':' read -r -a _extra <<< "$EXTRA_INCLUDE_DIRS"
  for d in "${_extra[@]}"; do add_if_dir "$d"; done
fi

# ---------- 全局状态 ----------
declare -A processed_files=()        # 已处理（递归防抖）
declare -A file_dependencies=()      # 文件 -> 直接可解析本地 .h 依赖（空格分隔）
declare -A realpath_cache=()         # include 解析缓存
declare -A header_set=()             # 收集到的本地 .h
declare -A dep_roots=()              # 外部依赖根 -> 1（包含标准库与第三方）
declare -A dep_headers_map=()        # 根 -> 原始 include 名（\n 分隔）
CYCLE_DETECTED=0

# ---------- 工具函数 ----------
check_file() { [[ -f "$1" ]] ; }
have_compiler() { command -v c++ >/dev/null 2>&1 || command -v g++ >/dev/null 2>&1; }
the_compiler()  { command -v c++ >/dev/null 2>&1 && echo c++ || echo g++; }

dep_root_of() {
  local name="$1"
  printf "%s" "${name%%/*}"   # "fmt/core.h" -> "fmt", "string" -> "string"
}

# 解析为本地绝对路径（仅 .h）
resolve_include() {
  local base_dir="$1"
  local inc="$2"
  local key="$base_dir|$inc"
  if [[ -n "${realpath_cache[$key]:-}" ]]; then
    echo "${realpath_cache[$key]}"; return 0
  fi
  [[ "$inc" != *.h ]] && { realpath_cache[$key]=""; echo ""; return 0; }

  # 1) 基于当前文件目录
  if [[ -f "$base_dir/$inc" ]]; then
    local rp; rp="$(cd "$base_dir" && cd "$(dirname "$inc")" && pwd)/$(basename "$inc")"
    realpath_cache[$key]="$rp"; echo "$rp"; return 0
  fi
  # 2) 脚本目录
  if [[ -f "$SCRIPT_DIR/$inc" ]]; then
    local rp; rp="$(cd "$SCRIPT_DIR" && cd "$(dirname "$inc")" && pwd)/$(basename "$inc")"
    realpath_cache[$key]="$rp"; echo "$rp"; return 0
  fi
  # 3) 搜索路径
  for dir in "${INCLUDE_SEARCH_DIRS[@]}"; do
    if [[ -f "$dir/$inc" ]]; then
      local rp; rp="$(cd "$dir" && cd "$(dirname "$inc")" && pwd)/$(basename "$inc")"
      realpath_cache[$key]="$rp"; echo "$rp"; return 0
    fi
  done
  # 4) 绝对/相对路径
  if [[ -f "$inc" ]]; then
    local rp; rp="$(cd "$(dirname "$inc")" && pwd)/$(basename "$inc")"
    realpath_cache[$key]="$rp"; echo "$rp"; return 0
  fi

  realpath_cache[$key]=""; echo ""
}

record_dependency() {
  local name="$1"
  local root; root="$(dep_root_of "$name")"
  dep_roots["$root"]=1
  dep_headers_map["$root"]+="$name"$'\n'
}

# ---- 更强大的 #include 抽取（兼容尾注释 / CRLF / 额外空白）----
# 捕获组 1 为分隔符（" 或 <），组 2 为文件名
INCLUDE_RE='^[[:space:]]*#include[[:space:]]+(["<])[[:space:]]*([^">[:space:]]+)[[:space:]]*[">][[:space:]]*(//.*|/\*.*\*/)?[[:space:]]*$'

parse_includes() {
  # 从单个文件读取 #include：
  #  - 返回：本地可解析 .h 的绝对路径列表
  #  - 同时：凡未解析为本地的，统一记为外部依赖（含标准库）
  local file_path="$1"
  local includes=()
  [[ ! -f "$file_path" ]] && { echo ""; return 0; }

  local base_dir; base_dir="$(dirname "$file_path")"
  while IFS= read -r line || [[ -n "$line" ]]; do
    if [[ "$line" =~ $INCLUDE_RE ]]; then
      local delim="${BASH_REMATCH[1]}"
      local name="${BASH_REMATCH[2]}"

      local took_local=0
      if [[ "$name" == *.h ]]; then
        local rp; rp="$(resolve_include "$base_dir" "$name")"
        if [[ -n "$rp" ]]; then
          includes+=("$rp")
          took_local=1
        fi
      fi

      if [[ $took_local -eq 0 ]]; then
        record_dependency "$name"
        # 引号 + .h 更像本地文件未找到，提示一下
        if [[ "$delim" == '"' && "$name" == *.h ]]; then
          log_warn "未找到本地头：$name（于 $file_path）"
        fi
      fi
    fi
  done < "$file_path"

  echo "${includes[@]}"
}

# ---- 全仓库扫描：将任意源文件中的 #include 直接纳入依赖（保证能抓到 <string>/<vector> 等）----
scan_all_sources_for_dependencies() {
  local count=0
  while IFS= read -r src; do
    while IFS= read -r line || [[ -n "$line" ]]; do
      if [[ "$line" =~ $INCLUDE_RE ]]; then
        local name="${BASH_REMATCH[2]}"
        # 如果可以在搜索路径解析为本地 .h，我们会在递归里加入 header_set；这里无论如何先记录依赖，确保 <string> 等被统计
        record_dependency "$name"
      fi
    done < "$src"
    ((count++)) || true
  done < <(find . -type f \( -name '*.cc' -o -name '*.cpp' -o -name '*.cxx' -o -name '*.hpp' -o -name '*.hh' -o -name '*.h' \) 2>/dev/null)
  log_info "全仓库扫描完成：${count} 个文件"
}

collect_dependencies() {
  local file_path="$1"
  local depth="${2:-0}"

  [[ -z "$file_path" ]] && return 0
  [[ "${processed_files[$file_path]:-}" == "1" ]] && return 0
  (( depth > 400 )) && { log_warn "递归过深（疑似循环）：$file_path"; return 0; }

  processed_files["$file_path"]=1

  # 本地 .h 进入集合
  if [[ "$file_path" == *.h && -f "$file_path" ]]; then
    header_set["$file_path"]=1
  fi

  # shellcheck disable=SC2207
  local deps=($(parse_includes "$file_path"))
  file_dependencies["$file_path"]="${deps[*]}"

  for d in "${deps[@]}"; do
    collect_dependencies "$d" $((depth+1))
  done
}

get_topo_headers() {
  local -a result=()
  declare -A visited=()
  declare -A temp=()

  dfs() {
    local f="$1"
    [[ -z "$f" ]] && return 0
    if [[ "${temp[$f]:-}" == "1" ]]; then CYCLE_DETECTED=1; return 0; fi
    [[ "${visited[$f]:-}" == "1" ]] && return 0
    temp["$f"]=1
    local deps="${file_dependencies[$f]:-}"
    for d in $deps; do dfs "$d" || true; done
    temp["$f"]=0; visited["$f"]=1
    [[ "$f" == *.h ]] && result+=("$f")
  }

  for f in "${!header_set[@]}"; do dfs "$f" || true; done
  awk 'NF && !seen[$0]++' < <(printf "%s\n" "${result[@]}")
}

# ---------- 版本探测 ----------
run_cpp_macros() {
  local inc_stmt="$1"  # e.g. "#include <string>"
  local cxx; cxx="$(the_compiler)"
  echo "$inc_stmt"$'\nint main(){}' | "$cxx" -E -dM -xc++ - 2>/dev/null || true
}

detect_stdlib_version() {
  # 从一个标准库头推断实现与版本
  local header="$1"
  have_compiler || { echo ""; return 0; }
  local macros; macros="$(run_cpp_macros "#include <${header}>")"

  if printf "%s\n" "$macros" | grep -q '\b_LIBCPP_VERSION\b'; then
    # libc++
    local v; v="$(printf "%s\n" "$macros" | awk '/\b_LIBCPP_VERSION\b/ {print $3; exit}')"
    if [[ -n "$v" ]]; then
      if [[ "$v" =~ ^[0-9]+$ && ${#v} -ge 3 ]]; then
        local n="$v" maj min pat
        if   (( ${#n} == 5 )); then maj=$((10#${n:0:2})); min=$((10#${n:2:2})); pat=$((10#${n:4:1}))
        elif (( ${#n} == 4 )); then maj=$((10#${n:0:1})); min=$((10#${n:1:2})); pat=$((10#${n:3:1}))
        else maj="$n"; min=0; pat=0; fi
        echo "libc++ $maj.$min.$pat"; return 0
      fi
      echo "libc++ $v"; return 0
    fi
  else
    # libstdc++
    local rel; rel="$(printf "%s\n" "$macros" | awk '/\b_GLIBCXX_RELEASE\b/ {print $3; exit}')"
    if [[ -n "$rel" ]]; then echo "libstdc++ $rel"; return 0; fi
    local datecode; datecode="$(printf "%s\n" "$macros" | awk '/\b__GLIBCXX__\b/ {print $3; exit}')"
    if [[ -n "$datecode" ]]; then echo "libstdc++ (GLIBCXX=$datecode)"; return 0; fi
  fi

  local cver; cver="$($(the_compiler) --version 2>/dev/null | head -n1 || true)"
  [[ -n "$cver" ]] && { echo "C++ 标准库（$cver）"; return 0; }
  echo "C++ 标准库（版本未知）"
}

pkg_name_for_root() {
  local root="$1"
  case "$root" in
    fmt) echo "fmt" ;;
    spdlog) echo "spdlog" ;;
    boost) echo "boost" ;;
    Eigen|Eigen3|eigen3|eigen) echo "eigen3" ;;
    protobuf) echo "protobuf" ;;
    absl|abseil) echo "absl" ;;
    gsl) echo "gsl" ;;
    gtest|gmock|googletest) echo "gtest" ;;
    range|range-v3|rangev3) echo "range-v3" ;;
    cxxopts) echo "cxxopts" ;;
    yaml-cpp|yaml) echo "yaml-cpp" ;;
    nlohmann) echo "nlohmann_json" ;;
    sqlite3|sqlite) echo "sqlite3" ;;
    *) echo "" ;;
  esac
}

detect_version_by_pkgconfig() {
  local pkg="$1"
  command -v pkg-config >/dev/null 2>&1 || { echo ""; return 0; }
  pkg-config --modversion "$pkg" 2>/dev/null || echo ""
}

detect_version_by_macros_third() {
  local root="$1"
  local first_header="$2"
  have_compiler || { echo ""; return 0; }
  local macros; macros="$(run_cpp_macros "#include <${first_header}>")"

  case "$root" in
    fmt)
      local maj min pat
      maj="$(printf "%s\n" "$macros" | awk '/\bFMT_VERSION_MAJOR\b/ {print $3; exit}')"
      min="$(printf "%s\n" "$macros" | awk '/\bFMT_VERSION_MINOR\b/ {print $3; exit}')"
      pat="$(printf "%s\n" "$macros" | awk '/\bFMT_VERSION_PATCH\b/ {print $3; exit}')"
      [[ -n "$maj$min$pat" ]] && { echo "$maj.$min.$pat"; return 0; }
      ;;
    spdlog)
      local maj min pat
      maj="$(printf "%s\n" "$macros" | awk '/\bSPDLOG_VER_MAJOR\b/ {print $3; exit}')"
      min="$(printf "%s\n" "$macros" | awk '/\bSPDLOG_VER_MINOR\b/ {print $3; exit}')"
      pat="$(printf "%s\n" "$macros" | awk '/\bSPDLOG_VER_PATCH\b/ {print $3; exit}')"
      [[ -n "$maj$min$pat" ]] && { echo "$maj.$min.$pat"; return 0; }
      ;;
    boost)
      local libv; libv="$(printf "%s\n" "$macros" | awk -F\" '/\bBOOST_LIB_VERSION\b/ {print $2; exit}')"
      if [[ -n "$libv" ]]; then echo "${libv//_/.}"; return 0; fi
      local iv; iv="$(printf "%s\n" "$macros" | awk '/\bBOOST_VERSION\b/ {print $3; exit}')"
      if [[ -n "$iv" ]]; then
        local maj=$(( iv / 100000 ))
        local min=$(( (iv / 100) % 1000 ))
        local pat=$(( iv % 100 ))
        echo "$maj.$min.$pat"; return 0
      fi
      ;;
    eigen|Eigen|Eigen3|eigen3)
      local w m p
      w="$(printf "%s\n" "$macros" | awk '/\bEIGEN_WORLD_VERSION\b/ {print $3; exit}')"
      m="$(printf "%s\n" "$macros" | awk '/\bEIGEN_MAJOR_VERSION\b/ {print $3; exit}')"
      p="$(printf "%s\n" "$macros" | awk '/\bEIGEN_MINOR_VERSION\b/ {print $3; exit}')"
      [[ -n "$w$m$p" ]] && { echo "$w.$m.$p"; return 0; }
      ;;
    gtest|gmock|googletest)
      local maj min pat
      maj="$(printf "%s\n" "$macros" | awk '/\bGTEST_VERSION_MAJOR\b/ {print $3; exit}')"
      min="$(printf "%s\n" "$macros" | awk '/\bGTEST_VERSION_MINOR\b/ {print $3; exit}')"
      pat="$(printf "%s\n" "$macros" | awk '/\bGTEST_VERSION_PATCH\b/ {print $3; exit}')"
      [[ -n "$maj$min$pat" ]] && { echo "$maj.$min.$pat"; return 0; }
      ;;
  esac

  echo ""
}

# ---------- 输出 ----------
emit_directory_overview() {
  declare -A dir_to_files=()
  local rel
  for abs in "${!header_set[@]}"; do
    rel="$(python3 - "$abs" <<'PY'
import os,sys
p=os.path.abspath(sys.argv[1])
try:
    print(os.path.relpath(p, os.getcwd()))
except Exception:
    print(p)
PY
)"
    local dir="${rel%/*}"; [[ "$dir" == "$rel" ]] && dir="."
    dir_to_files["$dir"]+="$rel"$'\n'
  done

  echo "## 目录结构（仅本地 .h）"
  echo
  if [[ ${#dir_to_files[@]} -eq 0 ]]; then
    echo "_（未收集到本地 .h）_"
    echo; return
  fi

  for dir in $(printf "%s\n" "${!dir_to_files[@]}" | sort); do
    echo "### $dir"; echo
    printf "%s" "${dir_to_files[$dir]}" | sort | while IFS= read -r f; do
      [[ -n "$f" ]] && echo "- \`$f\`"
    done
    echo
  done
}

emit_dependencies_table() {
  echo "## 依赖清单（不展开源码；包含标准库与第三方）"
  echo
  if [[ ${#dep_roots[@]} -eq 0 ]]; then
    echo "_（未检测到外部依赖）_"
    echo; return
  fi

  echo "| 依赖根 | 版本 | 头文件示例 | 来源说明 |"
  echo "|---|---|---|---|"

  local roots_sorted; roots_sorted="$(printf "%s\n" "${!dep_roots[@]}" | sort)"
  while IFS= read -r root; do
    [[ -z "$root" ]] && continue
    local headers; headers="$(printf "%s" "${dep_headers_map[$root]}" | sed '/^$/d' | sort -u)"
    local first_header; first_header="$(printf "%s\n" "$headers" | head -n1)"

    local version="" source=""
    # 无斜杠：大概率是标准库，如 string / vector / iostream / cstdio / cstdlib / typeinfo / fstream / unordered_set
    if [[ "$first_header" != */* && -n "$first_header" ]]; then
      version="$(detect_stdlib_version "$first_header")"
      if [[ -n "$version" ]]; then
        printf "| %s | %s | %s | %s |\n" "$root" "$version" "$first_header" "C++ 标准库"
        continue
      fi
    fi

    # 第三方：pkg-config
    local pkg; pkg="$(pkg_name_for_root "$root")"
    if [[ -n "$pkg" ]]; then
      version="$(detect_version_by_pkgconfig "$pkg")"
      if [[ -n "$version" ]]; then
        printf "| %s | %s | %s | %s |\n" "$root" "$version" "${first_header:-—}" "pkg-config:$pkg"
        continue
      fi
    fi

    # 第三方：版本宏
    if [[ -n "$first_header" ]]; then
      version="$(detect_version_by_macros_third "$root" "$first_header")"
      if [[ -n "$version" ]]; then
        printf "| %s | %s | %s | %s |\n" "$root" "$version" "$first_header" "版本宏"
        continue
      fi
    fi

    # 兜底
    if [[ -z "$version" ]]; then
      if [[ "$first_header" != */* && -n "$first_header" ]]; then
        local cver; cver="$($(the_compiler) --version 2>/dev/null | head -n1 || true)"
        [[ -n "$cver" ]] && version="$cver"
        printf "| %s | %s | %s | %s |\n" "$root" "${version:-未知}" "$first_header" "兜底"
      else
        printf "| %s | %s | %s | %s |\n" "$root" "未知" "${first_header:-—}" "未识别/无版本信息"
      fi
    fi
  done <<< "$roots_sorted"

  echo
}

emit_headers_source() {
  echo "## 头文件源码"
  echo
  local -a ordered_headers=()
  while IFS= read -r h; do [[ -n "$h" ]] && ordered_headers+=("$h"); done < <(get_topo_headers)
  if [[ ${#ordered_headers[@]} -eq 0 && ${#header_set[@]} -gt 0 ]]; then
    ordered_headers=($(printf "%s\n" "${!header_set[@]}" | sort))
  fi

  for f in "${ordered_headers[@]}"; do
    [[ -f "$f" ]] || continue
    local rel; rel="$(python3 - "$f" <<'PY'
import os,sys
p=os.path.abspath(sys.argv[1])
try:
    print(os.path.relpath(p, os.getcwd()))
except Exception:
    print(p)
PY
)"
    echo "### $(basename "$f")"
    echo
    echo "**路径**: \`$rel\`"
    echo
    echo '```cpp'
    cat "$f"
    echo '```'
    echo
  done
}

# ---------- 入口函数源码 ----------
emit_entrance_functions() {
  echo "## 入口函数源码"
  echo
  
  # 检查并输出 ct_entry.cc
  if [[ -f "ct_entry.cc" ]]; then
    echo "### ct_entry.cc"
    echo
    echo "**路径**: \`./ct_entry.cc\`"
    echo
    echo '```cpp'
    cat "ct_entry.cc"
    echo '```'
    echo
  elif [[ -f "$SCRIPT_DIR/ct_entry.cc" ]]; then
    echo "### ct_entry.cc"
    echo
    echo "**路径**: \`$SCRIPT_DIR/ct_entry.cc\`"
    echo
    echo '```cpp'
    cat "$SCRIPT_DIR/ct_entry.cc"
    echo '```'
    echo
  else
    echo "_（未找到入口函数文件）_"
    echo
  fi
}

# ---------- 主流程 ----------
main() {
  log_info "开始解析与收集（包含标准库/第三方依赖检测）"
  : > "$OUTPUT_FILE"

  # 入口：ct_entry.cc（若存在）
  if   [[ -f "ct_entry.cc" ]]; then collect_dependencies "ct_entry.cc" 0
  elif [[ -f "$SCRIPT_DIR/ct_entry.cc" ]]; then collect_dependencies "$SCRIPT_DIR/ct_entry.cc" 0
  else
    log_warn "未找到 ct_entry.cc；将通过补充入口 + 全仓库扫描收集。"
  fi

  # 补充入口：一些常见本地头，便于把树挂起来
  for maybe in df_framework.h df_cfg_build.h util.h opt_concat.h opt_constant.h opt_copy_propagate.h opt_deadcode_eliminate.h opt_loop_motion.h opt_one_or_zero_expr.h; do
    if   [[ -f "$maybe" ]]; then collect_dependencies "$maybe" 0
    elif [[ -f "$SCRIPT_DIR/$maybe" ]]; then collect_dependencies "$SCRIPT_DIR/$maybe" 0
    fi
  done

  # 全仓库扫描（确保能抓到 <string>/<vector>/<cstdio>/<fstream>/...）
  if [[ "$SCAN_ALL_SOURCES" == "1" ]]; then
    log_info "进行全仓库 #include 抽取扫描（不会展开源码，只记录依赖）……"
    scan_all_sources_for_dependencies
  fi

  log_ok "本地头文件数：${#header_set[@]}；外部依赖根数（含标准库）：${#dep_roots[@]}"

  # ---------- 写入 Markdown ----------
  {
    echo "# 项目框架及具体代码"
    echo
    echo "- **本地头文件数**: ${#header_set[@]}"
    echo "- **外部依赖根数**: ${#dep_roots[@]}"
    echo "- **入口函数数**: $(if [[ -f "ct_entry.cc" ]]; then echo 1; else echo 0; fi)"
    echo "- **生成时间**: $(date)"
    echo "- **生成目录**: $(pwd)"
    echo
  } >> "$OUTPUT_FILE"

  emit_directory_overview >> "$OUTPUT_FILE"
  emit_dependencies_table >> "$OUTPUT_FILE"
  emit_headers_source >> "$OUTPUT_FILE"
  emit_entrance_functions >> "$OUTPUT_FILE"

  log_ok "已写入：$OUTPUT_FILE"
  log_info "如依赖表仍未出现某些标准库条目，请确认："
  log_info "  - 这些 #include 是否确实存在于仓库文件（可用 SCAN_ALL_SOURCES=1；默认已开启）"
  log_info "  - 所在行没有被注释掉；正则已支持尾随注释与空白"
  log_info "  - 环境存在可用编译器（c++/g++）用于版本识别（非必须，仅影响“版本”列）"
}

main "$@"
