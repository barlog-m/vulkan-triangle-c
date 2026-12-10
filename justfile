# justfile
build_dir    := "build"
malloc_debug := "/usr/lib/libc_malloc_debug.so"
lsan_supp    := justfile_directory() / "lsan.supp"

update:
    cmake -DCMAKE_BUILD_TYPE=Debug -B {{build_dir}}

build: update
    cmake --build {{build_dir}} --parallel

[env("LD_PRELOAD", malloc_debug)]
[env("GLIBC_TUNABLES", "glibc.malloc.check=3")]
[env("VK_LAYER_PRINTF_ENABLE", "1")]
[env("VK_LAYER_PRINTF_BUFFER_SIZE", "1048576")]
[env("VK_LAYER_PRINTF_VERBOSE", "1")]
[env("LSAN_OPTIONS", "suppressions=" + lsan_supp + ":fast_unwind_on_malloc=0:symbolize=1")]
run: build
    ./bin/vulkan-triangle-c

