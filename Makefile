CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Icore
BUILD_DIR = build

ROUTING_SRCS = core/routing/Graph.cpp core/routing/RoutingEngine.cpp

TESTS = \
	$(BUILD_DIR)/test_routing \
	$(BUILD_DIR)/account_test \
	$(BUILD_DIR)/fleet_test \
	$(BUILD_DIR)/student_test \
	$(BUILD_DIR)/search_bst_test \
	$(BUILD_DIR)/trip_test \
	$(BUILD_DIR)/benchmark_test \
	$(BUILD_DIR)/e2e_dryrun_test \
	$(BUILD_DIR)/qa_full_test

.PHONY: all clean run_all_tests

all: $(BUILD_DIR)/console_app $(TESTS)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/console_app: console/main_console.cpp $(ROUTING_SRCS) | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) console/main_console.cpp $(ROUTING_SRCS) -o $@

$(BUILD_DIR)/test_routing: tests/test_routing.cpp $(ROUTING_SRCS) | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) tests/test_routing.cpp $(ROUTING_SRCS) -o $@

$(BUILD_DIR)/account_test: tests/account_test.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) tests/account_test.cpp -o $@

$(BUILD_DIR)/fleet_test: tests/fleet_test.cpp $(ROUTING_SRCS) | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) tests/fleet_test.cpp $(ROUTING_SRCS) -o $@

$(BUILD_DIR)/student_test: tests/student_test.cpp $(ROUTING_SRCS) | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) tests/student_test.cpp $(ROUTING_SRCS) -o $@

$(BUILD_DIR)/search_bst_test: tests/search_bst_test.cpp $(ROUTING_SRCS) | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) tests/search_bst_test.cpp $(ROUTING_SRCS) -o $@

$(BUILD_DIR)/trip_test: tests/trip_test.cpp $(ROUTING_SRCS) | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) tests/trip_test.cpp $(ROUTING_SRCS) -o $@

$(BUILD_DIR)/benchmark_test: tests/benchmark_test.cpp $(ROUTING_SRCS) | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) tests/benchmark_test.cpp $(ROUTING_SRCS) -o $@

$(BUILD_DIR)/e2e_dryrun_test: tests/e2e_dryrun_test.cpp $(ROUTING_SRCS) | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) tests/e2e_dryrun_test.cpp $(ROUTING_SRCS) -o $@

$(BUILD_DIR)/qa_full_test: tests/qa_full_test.cpp $(ROUTING_SRCS) | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) tests/qa_full_test.cpp $(ROUTING_SRCS) -o $@

run_all_tests: $(TESTS)
	@for t in $(TESTS); do \
		echo "=== Running $$t ==="; \
		$$t || exit 1; \
	done
	@echo "=== ALL TESTS PASSED ==="

clean:
	rm -rf $(BUILD_DIR)
