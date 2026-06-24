module;

#include <chrono>
#include <exception>
#include <string>

export module weqeqq.test:runner;

import :assertion;
import :registry;
import :reporter;
import :result;

namespace weqeqq::test {

export int Run(int, char**) {
  using Clock = std::chrono::steady_clock;

  int passed = 0;
  int failed = 0;
  const auto run_start = Clock::now();

  for (const SuiteData& suite : Registry::Instance().Suites()) {
    ReportSuiteStart(suite.name);
    for (const TestCase& test : suite.tests) {
      TestResult result;
      result.name = test.name;
      CurrentSink() = &result;

      try {
        for (const auto& hook : suite.before_each) {
          hook();
        }
        test.body();
      } catch (const RequireAborted&) {
        result.aborted = true;
      } catch (const std::exception& error) {
        result.failures.push_back(Failure{std::string("unexpected exception: ") + error.what(),
                    test.location});
      } catch (...) {
        result.failures.push_back(Failure{"unexpected exception of unknown type", test.location});
      }

      for (const auto& hook : suite.after_each) {
        try {
          hook();
        } catch (...) {
          result.failures.push_back(Failure{"exception thrown from AfterEach", test.location});
        }
      }

      CurrentSink() = nullptr;

      if (result.Passed()) {
        ++passed;
      } else {
        ++failed;
      }
      ReportTestResult(result);
    }
  }

  const auto total = std::chrono::duration_cast<std::chrono::nanoseconds>(Clock::now() - run_start);
  ReportSummary(passed, failed, total);
  return failed == 0 ? 0 : 1;
}

}
