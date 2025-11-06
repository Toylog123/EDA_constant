### x-epic ###
.PHONY: clean
PREPROCESS_HREADER=/root/Galaxsim/bin/xguard_headers.sh
CXX=clang++
CXXFLAGS=-Werror -Wno-error=uninitialized -Wno-error=infinite-recursion
XGUARD_CACHE=695350
.DEFAULT_GOAL := /root/src2_chl/xsim
target_link: /root/src2_chl/xsim
xsim_lib.so: FORCE_XSIM
	$(CXX) -shared -Wl,-Bsymbolic,--strip-all,-O3 -fuse-ld=/root/Galaxsim/toolchain/mold/bin/mold -Wl,-L/root/Galaxsim/toolchain/gcc/9.5.0/lib64 -Wl,-rpath /root/Galaxsim/lib -Wl,-rpath /root/Galaxsim/toolchain/gcc/9.5.0/lib64 -o $@ /root/Galaxsim/lib/inlineLib.o /root/Galaxsim/lib/xgateLib.o -Wl,@filelist_xsim -L/root/Galaxsim/lib -Wl,--whole-archive -lgalaxsim_rt -Wl,--no-whole-archive 

/root/src2_chl/xsim:  xsim_lib.so 
	@set -e; $(CXX) -Wl,--disable-new-dtags -lz  -lz -Wl,--dynamic-list=/root/Galaxsim/include/dpi_export_func.txt -Wl,--dynamic-list=vpi_export_symbols.txt  -Wl,-rpath /root/Galaxsim/lib  -Wl,-rpath,'$$ORIGIN/xsim.src',-rpath,'$$ORIGIN/xsim.usr_libs' -Wl,-allow-shlib-undefined -fuse-ld=/root/Galaxsim/toolchain/mold/bin/mold -Wl,-L/root/Galaxsim/toolchain/gcc/9.5.0/lib64  -Wl,-rpath /root/Galaxsim/toolchain/gcc/9.5.0/lib64  -I/root/Galaxsim/include -o $@ /root/Galaxsim/lib/start.o  malloc_conf.cc /root/Galaxsim/lib/libjemalloc_prof.so.2    xsim_lib.so      -x none -L/root/Galaxsim/lib -L./ -Wl,--whole-archive  -Wl,--no-whole-archive  -lgalaxsim_util -lgalaxsim_sim_init -lgalaxsim_sim_vpi  -lsystemc -lgst_router -lmpi   -ldumper -ltcl8.6 -lxcu_strid -lxcu_message -lxcu_misc -lxcu_sourcel -lrbs-shared -lcommon_option -lxcovdb -lxicc -lprotobuf -llinenoise -levent -ldl -lrt -lrcs  -lunwind -lpthread -lboost_program_options -lboost_regex -levent_pthreads -lgmp -lboost_filesystem -ljsoncpp -lyaml-cpp -lz -latomic  dpi_stub.cc; $(PREPROCESS_HREADER) --del
clean:
	rm -f *.o
FORCE_XSIM:
