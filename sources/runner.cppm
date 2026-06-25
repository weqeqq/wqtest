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

export struct RunOptions {
  std::string filter;      // empty = run everything
  bool bail = false;       // stop after the first failing test
  bool list_only = false;  // list suites/tests and exit without running
};

namespace {

bool Matches(const RunOptions& options, const SuiteData& suite,
             const TestCase& test) {
  if (options.filter.empty()) {
    return true;
  }
  return suite.name.find(options.filter) != std::string::npos ||
         test.name.find(options.filter) != std::string::npos;
}

}  // namespace

export int RunTests(const RunOptions& options) {
  using Clock = std::chrono::steady_clock;

  if (options.list_only) {
    ReportListing(Registry::Instance().Suites());
    return 0;
  }

  int passed = 0;
  int failed = 0;
  bool stop = false;
  const auto run_start = Clock::now();

  for (const SuiteData& suite : Registry::Instance().Suites()) {
    if (stop) {
      break;
    }
    bool suite_started = false;

    for (const TestCase& test : suite.tests) {
      if (!Matches(options, suite, test)) {
        continue;
      }
      if (!suite_started) {
        ReportSuiteStart(suite.name);
        suite_started = true;
      }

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

      if (!result.Passed() && options.bail) {
        stop = true;
        break;
      }
    }
  }

  const auto total = std::chrono::duration_cast<std::chrono::nanoseconds>(Clock::now() - run_start);
  ReportSummary(passed, failed, total);
  return failed == 0 ? 0 : 1;
}

}
