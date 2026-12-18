.PHONY: lint coverage build

lint:
	cppcheck --enable=warning,style,performance,portability \
		--error-exitcode=1 \
		--suppress=missingIncludeSystem \
		-I include -I include/core -I include/customer -I include/staff \
		-I include/materials -I include/equipment -I include/projects \
		-I include/finance -I include/safety -I include/company \
		src cli tests

coverage:
	cmake -B build -DCMAKE_BUILD_TYPE=Debug
	cmake --build build --target construction_lib_cov construction_tests -j
	ctest --test-dir build --output-on-failure
	gcovr --root . build \
		--filter "src/" \
		--exclude "cli/main.cpp" \
		--fail-under-line 90 \
		--print-summary

build:
	cmake -B build -DCMAKE_BUILD_TYPE=Release
	cmake --build build --target construction_cli -j

