import os
import tkinter as tk
from tkinter import filedialog, messagebox, ttk
from pathlib import Path
import mimetypes

class FolderToMarkdown:
    def __init__(self):
        self.root = tk.Tk()
        self.root.withdraw()
        self.output_content = []
        # 扩展代码文件类型映射
        self.code_extensions = {
            # Python相关文件
            '.py': 'python', 
            # C/C++相关文件
            '.c': 'c', '.h': 'c', '.cpp': 'cpp', '.hpp': 'cpp', '.cc': 'cpp', '.hh': 'cpp',
            # Verilog相关文件
            '.v': 'verilog', '.vh': 'verilog', '.sv': 'systemverilog', '.svh': 'systemverilog',
            # 文本和表格相关文件
            '.txt': 'text', '.md': 'markdown', '.markdown': 'markdown',
            '.csv': 'csv', '.tsv': 'csv',
            '.ini': 'ini', '.cfg': 'ini', '.conf': 'ini',
            '.log': 'log',
            '.rpt': 'text',
            # JSON文件
            '.json': 'json'
        }
        # 所有支持的文件类型，用于GUI选择
        self.all_file_types = {
            '.py': 'Python 文件',
            '.c': 'C 文件',
            '.h': 'C 头文件',
            '.cpp': 'C++ 文件',
            '.hpp': 'C++ 头文件',
            '.cc': 'C++ 文件',
            '.hh': 'C++ 头文件',
            '.v': 'Verilog 文件',
            '.vh': 'Verilog 头文件',
            '.sv': 'SystemVerilog 文件',
            '.svh': 'SystemVerilog 头文件',
            '.txt': '文本文件',
            '.md': 'Markdown 文件',
            '.markdown': 'Markdown 文件',
            '.csv': 'CSV 文件',
            '.tsv': 'TSV 文件',
            '.ini': 'INI 配置文件',
            '.cfg': '配置文件',
            '.conf': '配置文件',
            '.log': '日志文件',
            '.rpt': '报告文件',
            '.json': 'JSON 文件'
        }
        # 保存用户上次选择的文件类型（默认全选）
        self.last_selected_extensions = set(self.all_file_types.keys())
    
    def select_folder(self):
        folder_path = filedialog.askdirectory(title="请选择要整理的文件夹", initialdir=os.getcwd())
        if not folder_path:
            return None
        return Path(folder_path)
    
    def select_file_types(self):
        """显示文件类型选择对话框，让用户选择要处理的文件类型"""
        # 创建临时窗口
        dialog = tk.Toplevel(self.root)
        dialog.title("选择文件类型")
        dialog.geometry("500x400")
        dialog.resizable(True, True)
        
        # 创建滚动条
        scrollbar = tk.Scrollbar(dialog)
        scrollbar.pack(side=tk.RIGHT, fill=tk.Y)
        
        # 创建Canvas用于放置所有复选框
        canvas = tk.Canvas(dialog, yscrollcommand=scrollbar.set)
        canvas.pack(side=tk.LEFT, fill=tk.BOTH, expand=True)
        scrollbar.config(command=canvas.yview)
        
        # 创建一个框架来容纳所有复选框
        checkbox_frame = tk.Frame(canvas)
        canvas.create_window((0, 0), window=checkbox_frame, anchor="nw")
        
        # 绑定鼠标滚轮事件
        def on_mousewheel(event):
            canvas.yview_scroll(int(-1*(event.delta/120)), "units")
        
        # 为canvas和checkbox_frame绑定滚轮事件
        canvas.bind_all("<MouseWheel>", on_mousewheel)
        
        # 存储选中的文件类型（使用上次的选择作为默认值）
        self.selected_extensions = {ext: tk.BooleanVar(value=(ext in self.last_selected_extensions)) for ext in self.all_file_types}
        
        # 添加所有文件类型到列表中
        for ext, description in self.all_file_types.items():
            # 创建复选框
            frame = tk.Frame(checkbox_frame)
            checkbox = tk.Checkbutton(frame, text=f"{description} ({ext})")
            checkbox.pack(side=tk.LEFT, padx=5, pady=2)
            
            # 将复选框与变量关联
            checkbox.config(variable=self.selected_extensions[ext])
            
            # 将帧添加到复选框框架
            frame.pack(fill=tk.X, padx=5, pady=2)
        
        # 更新Canvas的滚动区域
        checkbox_frame.update_idletasks()
        canvas.config(scrollregion=canvas.bbox("all"))
        
        # 创建按钮框架
        button_frame = tk.Frame(dialog)
        button_frame.pack(side=tk.BOTTOM, fill=tk.X, padx=5, pady=5)
        
        # 全选按钮
        def select_all():
            for var in self.selected_extensions.values():
                var.set(True)
        
        # 全不选按钮
        def select_none():
            for var in self.selected_extensions.values():
                var.set(False)
        
        # 确定按钮
        def confirm():
            # 保存用户的选择
            self.last_selected_extensions = {ext for ext, var in self.selected_extensions.items() if var.get()}
            # 解绑鼠标滚轮事件
            canvas.unbind_all("<MouseWheel>")
            dialog.destroy()
        
        # 创建按钮
        select_all_btn = tk.Button(button_frame, text="全选", command=select_all)
        select_all_btn.pack(side=tk.LEFT, padx=5)
        
        select_none_btn = tk.Button(button_frame, text="全不选", command=select_none)
        select_none_btn.pack(side=tk.LEFT, padx=5)
        
        confirm_btn = tk.Button(button_frame, text="确定", command=confirm, bg="lightblue")
        confirm_btn.pack(side=tk.RIGHT, padx=5)
        
        # 等待对话框关闭
        dialog.grab_set()
        self.root.wait_window(dialog)
        
        # 返回选中的文件类型
        selected = [ext for ext, var in self.selected_extensions.items() if var.get()]
        return selected
    
    def is_code_file(self, file_path):
        # 检查文件扩展名是否在用户选择的列表中
        ext = file_path.suffix.lower()
        return ext in self.code_extensions and ext in self.last_selected_extensions
    
    def get_code_language(self, file_path):
        return self.code_extensions.get(file_path.suffix.lower(), 'text')
    
    def read_file_content(self, file_path):
        try:
            file_size = file_path.stat().st_size
            if file_size > 1024 * 1024:
                return f"# 文件过大 ({file_size} 字节)，跳过内容显示"
            
            with open(file_path, 'r', encoding='utf-8') as f:
                return f.read()
        except UnicodeDecodeError:
            try:
                with open(file_path, 'r', encoding='gbk') as f:
                    return f.read()
            except:
                return "# 无法读取文件内容 (编码问题)"
        except Exception as e:
            return f"# 读取文件时出错: {str(e)}"
    
    def get_file_language(self, file_path):
        """获取文件的正确语言标记"""
        if self.is_code_file(file_path):
            return self.get_code_language(file_path)
        
        # 对于非代码文件，根据MIME类型或扩展名确定语言
        mime_type, _ = mimetypes.guess_type(file_path.name)
        if mime_type:
            if mime_type.startswith('text/'):
                # 文本文件
                subtype = mime_type.split('/')[1]
                if subtype in ['html', 'css', 'javascript', 'xml']:
                    return subtype
                return 'text'
            elif mime_type in ['application/json', 'application/xml']:
                return mime_type.split('/')[1]  # json 或 xml
        
        # 根据扩展名判断
        ext = file_path.suffix.lower()
        if ext in ['.log']:
            return 'log'
        elif ext in ['.csv', '.tsv']:
            return 'csv'
        elif ext in ['.ini', '.cfg', '.conf']:
            return 'ini'
        
        # 默认返回text
        return 'text'
    
    def is_text_file(self, file_path):
        """判断是否为文本文件"""
        try:
            # 检查文件大小
            file_size = file_path.stat().st_size
            if file_size > 1024 * 1024:  # 大于1MB的文件视为二进制文件
                return False
            
            # 尝试读取文件内容来判断是否为文本文件
            with open(file_path, 'rb') as f:
                chunk = f.read(1024)
                if b'\0' in chunk:  # 二进制文件通常包含空字节
                    return False
                
                # 检查是否大部分字符都是可打印的
                text_chars = bytearray({7,8,9,10,12,13,27} | set(range(0x20, 0x100)) - {0x7f})
                return not bool(chunk.translate(None, text_chars))
        except:
            return False
    
    def process_directory(self, directory, level=1, relative_path=""):
        """处理目录，level表示标题级别"""
        try:
            # 当前目录的标题
            if level == 1:
                # 根目录使用一级标题
                title = f"# 📁 {directory.name}"
                self.output_content.append(title)
                self.output_content.append("")
            else:
                # 子目录使用相应级别的标题
                title_level = "#" * min(level, 6)  # Markdown最多支持6级标题
                title = f"{title_level} 📁 {relative_path}{directory.name}"
                self.output_content.append(title)
                self.output_content.append("")
            
            # 获取目录内容并排序（文件夹在前，文件在后）
            items = []
            for item in directory.iterdir():
                if item.name.startswith('.'):
                    continue
                items.append(item)
            
            # 排序：文件夹在前，按字母顺序
            folders = [item for item in items if item.is_dir()]
            files = [item for item in items if item.is_file()]
            
            folders.sort(key=lambda x: x.name.lower())
            files.sort(key=lambda x: x.name.lower())
            
            sorted_items = folders + files
            
            # 如果有内容，添加目录结构
            if sorted_items:
                self.output_content.append(f"{'#' * min(level+1, 6)} 📋 目录结构")
                self.output_content.append("")
                self._generate_tree_structure(sorted_items, 0)
                self.output_content.append("")
            
            # 处理文件内容 - 只处理用户选择的文件类型
            relevant_files = [f for f in files if f.suffix.lower() in self.code_extensions and f.suffix.lower() in self.last_selected_extensions]
            if relevant_files:
                self.output_content.append(f"{'#' * min(level+1, 6)} 📄 文件内容")
                self.output_content.append("")
                
                for file_path in relevant_files:
                    file_size = file_path.stat().st_size
                    size_str = f" ({file_size} 字节)" if file_size < 1024 else f" ({file_size/1024:.1f} KB)"
                    
                    # 文件标题（使用比当前目录低一级的标题）
                    file_title_level = "#" * min(level + 1, 6)
                    self.output_content.append(f"{file_title_level} 📄 {file_path.name}{size_str}")
                    self.output_content.append("")
                    
                    # 获取正确的语言标记
                    language = self.get_file_language(file_path)
                    
                    # 这些文件类型都是文本文件，直接读取内容
                    content = self.read_file_content(file_path)
                    self.output_content.append(f"```{language}")
                    self.output_content.append(content)
                    self.output_content.append("```")
                    self.output_content.append("")
            
            # 如果有被忽略的文件，显示数量
            ignored_count = len(files) - len(relevant_files)
            if ignored_count > 0:
                self.output_content.append(f"{'#' * min(level+1, 6)} 📋 忽略的文件")
                self.output_content.append("")
                self.output_content.append(f"*忽略了 {ignored_count} 个非选中文件类型*")
                self.output_content.append("")
            
            # 递归处理子目录
            for folder_path in folders:
                new_relative_path = f"{relative_path}{directory.name}/" if relative_path else f"{directory.name}/"
                self.process_directory(folder_path, level + 1, new_relative_path)
        
        except PermissionError:
            self.output_content.append(f"*无法访问目录: {directory.name}*")
            self.output_content.append("")
    
    def _generate_tree_structure(self, items, indent_level):
        """生成树形目录结构"""
        for item in items:
            indent = "    " * indent_level
            if item.is_dir():
                self.output_content.append(f"{indent}📁 {item.name}/")
                # 递归显示子目录内容
                try:
                    sub_items = []
                    for sub_item in item.iterdir():
                        if not sub_item.name.startswith('.'):
                            sub_items.append(sub_item)
                    
                    sub_folders = [i for i in sub_items if i.is_dir()]
                    # 只显示用户选择的文件类型
                    sub_files = [i for i in sub_items if i.is_file() and i.suffix.lower() in self.code_extensions and i.suffix.lower() in self.last_selected_extensions]
                    sub_folders.sort(key=lambda x: x.name.lower())
                    sub_files.sort(key=lambda x: x.name.lower())
                    
                    if sub_folders or sub_files:
                        self._generate_tree_structure(sub_folders + sub_files, indent_level + 1)
                except PermissionError:
                    self.output_content.append(f"{indent}    *无法访问*")
            else:
                # 只显示用户选择的文件类型
                if item.suffix.lower() in self.code_extensions and item.suffix.lower() in self.last_selected_extensions:
                    file_size = item.stat().st_size
                    size_str = f" ({file_size} 字节)" if file_size < 1024 else f" ({file_size/1024:.1f} KB)"
                    self.output_content.append(f"{indent}📄 {item.name}{size_str}")
    
    def generate_markdown(self):
        folder_path = self.select_folder()
        if not folder_path:
            return
        
        # 让用户选择要处理的文件类型
        selected_extensions = self.select_file_types()
        if not selected_extensions:
            messagebox.showwarning("警告", "请至少选择一种文件类型")
            return
        
        # 初始化输出内容
        self.output_content = []
        
        # 添加文档标题
        self.output_content.append(f"# 文件夹结构文档: {folder_path.name}")
        self.output_content.append("")
        self.output_content.append(f"**路径**: `{folder_path}`")
        self.output_content.append("")
        self.output_content.append("---")
        self.output_content.append("")
        
        # 处理文件夹
        self.process_directory(folder_path)
        
        # 添加大纲提示
        self.output_content.append("---")
        self.output_content.append("")
        self.output_content.append("> 💡 **提示**: 使用支持大纲的Markdown查看器可以方便地导航文档结构")
        self.output_content.append("")
        
        # 让用户选择输出路径和文件名
        default_filename = f"{folder_path.name}_结构文档.md"
        output_file = filedialog.asksaveasfilename(
            title="选择Markdown文件保存位置",
            defaultextension=".md",
            initialfile=default_filename,
            filetypes=[("Markdown文件", "*.md"), ("所有文件", "*.*")]
        )
        
        if not output_file:
            # 用户取消了保存
            messagebox.showinfo("取消", "已取消生成Markdown文件")
            return
        
        try:
            with open(output_file, 'w', encoding='utf-8') as f:
                f.write('\n'.join(self.output_content))
            
            messagebox.showinfo("完成", f"Markdown文档已生成:\n{output_file}")
            
            if messagebox.askyesno("打开文件", "是否打开生成的Markdown文件？"):
                os.startfile(output_file)
                
        except Exception as e:
            messagebox.showerror("错误", f"保存文件时出错: {str(e)}")
    
    def run(self):
        try:
            self.generate_markdown()
        except Exception as e:
            messagebox.showerror("错误", f"程序运行出错: {str(e)}")
        finally:
            self.root.quit()

import sys

if __name__ == "__main__":
    app = FolderToMarkdown()
    
    # 如果提供了命令行参数，使用第一个参数作为文件夹路径
    if len(sys.argv) > 1:
        folder_path = Path(sys.argv[1])
        if folder_path.exists() and folder_path.is_dir():
            # 选择所有文件类型
            app.selected_extensions = {ext: tk.BooleanVar(value=True) for ext in app.all_file_types}
            
            # 生成markdown
            app.output_content = []
            app.output_content.append(f"# 文件夹结构文档: {folder_path.name}")
            app.output_content.append("")
            app.output_content.append(f"**路径**: `{folder_path}`")
            app.output_content.append("")
            app.output_content.append("---")
            app.output_content.append("")
            
            # 处理文件夹
            app.process_directory(folder_path)
            
            # 添加大纲提示
            app.output_content.append("---")
            app.output_content.append("")
            app.output_content.append("> 💡 **提示**: 使用支持大纲的Markdown查看器可以方便地导航文档结构")
            app.output_content.append("")
            
            # 输出到文件
            output_file = f"{folder_path.name}_结构文档.md"
            with open(output_file, 'w', encoding='utf-8') as f:
                f.write('\n'.join(app.output_content))
            
            print(f"Markdown文档已生成: {output_file}")
        else:
            print(f"错误: {folder_path} 不是一个有效的文件夹路径")
    else:
        # 正常运行GUI版本
        app.run()