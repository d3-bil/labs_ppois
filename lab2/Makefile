CXX ?= g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Werror -Iinclude -Isrc
BUILD_DIR = build
APP = $(BUILD_DIR)/construction_cli
TEST_BIN = $(BUILD_DIR)/run_tests
HEADERS = $(wildcard include/construction/*.hpp src/cli/*.hpp)
TEST_FILES = $(wildcard tests/*.hpp tests/*.cpp)

.PHONY: all build test coverage lint clean

all: build

build: $(APP)

$(APP): src/main.cpp src/cli/company_app.cpp $(HEADERS)
	mkdir -p $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -O2 src/main.cpp src/cli/company_app.cpp $(LDFLAGS) -o $@

$(TEST_BIN): $(TEST_FILES) src/cli/company_app.cpp $(HEADERS)
	mkdir -p $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -O0 -g --coverage tests/run_tests.cpp src/cli/company_app.cpp -o $@

test: $(TEST_BIN)
	rm -f $(BUILD_DIR)/*.gcda
	./$(TEST_BIN)

coverage: test
	gcovr --root . --filter include/ --filter src/ --fail-under-line 90

lint:
	cppcheck --enable=warning,style,performance --inline-suppr --error-exitcode=1 -Iinclude -Isrc \
		--suppress=missingIncludeSystem --suppress=unusedFunction --suppress=useStlAlgorithm \
		--suppress=noExplicitConstructor --suppress=functionStatic include src

clean:
	rm -rf $(BUILD_DIR)
