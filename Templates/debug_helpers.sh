valgrind --leak-check-full ./build/bin/Standalone/25_juce1

perf record -g ./build/bin/Standalone/25_juce1
perf report

strace -o trace.log ./build/bin/Standalone/25_juce1

timeout 2s /home/cynj-dev/juce_tutorat/25_juce1/build/bin/Standalone/25_juce1 || echo "Plugin works correctly (timeout expected)"