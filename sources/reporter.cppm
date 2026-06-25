module;

#include <chrono>
#include <string_view>
#include <vector>

export module weqeqq.test:reporter;

import :registry;
import :result;

namespace weqeqq::test {

export void ReportSuiteStart(std::string_view suite_name);
export void ReportListing(const std::vector<SuiteData>& suites);
export void ReportTestResult(const TestResult& result);
export void ReportSummary(int passed, int failed,
                          std::chrono::nanoseconds total);

}  // namespace weqeqq::test
