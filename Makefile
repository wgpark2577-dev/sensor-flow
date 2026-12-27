# 긴 CMake 명령의 단축키. 실제 빌드는 CMake가 한다.
.PHONY: all test run clean rebuild lint cppcheck tidy

all: ; cmake -S . -B build && cmake --build build
test: all ; ctest --test-dir build --output-on-failure
run: all ; ./build/sensor-flow
clean: ; rm -rf build
rebuild: clean ; $(MAKE) all

# 정적분석. 문제가 나오면 실패한다.
lint: cppcheck tidy
cppcheck: ; cppcheck --enable=warning,performance,portability --std=c++17 --library=googletest --error-exitcode=1 -I src src tests
tidy: ; cmake -S . -B build && clang-tidy -p build --quiet src/*.cpp tests/*.cpp
