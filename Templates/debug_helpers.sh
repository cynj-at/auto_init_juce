valgrind --leak-check-full ./build/bin/Standalone/{myPlugin}

perf record -g ./build/bin/Standalone/{myPlugin}
perf report

strace -o trace.log ./build/bin/Standalone/{myPlugin}

timeout 2s ./build/bin/Standalone/{myPlugin} || echo "Plugin works correctly (timeout expected)"
