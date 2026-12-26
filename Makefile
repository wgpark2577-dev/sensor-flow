# 긴 CMake 명령의 단축키. 실제 빌드는 CMake가 한다.
.PHONY: all test run clean rebuild

all: ; cmake -S . -B build && cmake --build build
test: all ; ctest --test-dir build --output-on-failure
run: all ; ./build/sensor-flow
clean: ; rm -rf build
rebuild: clean ; $(MAKE) all
