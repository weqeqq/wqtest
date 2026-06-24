module;

#include <chrono>
#include <cstdio>
#include <print>
#include <string_view>
#include <unistd.h>

export module weqeqq.test:reporter;

import :result;

namespace weqeqq::test {
namespace {

bool UseColor() {
  static const bool tty = ::isatty(STDOUT_FILENO) != 0;
  return tty;
}

std::string_view Green() { return UseColor() ? "\x1b[32m" : ""; }
std::string_view Red() { return UseColor() ? "\x1b[31m" : ""; }
std::string_view Bold() { return UseColor() ? "\x1b[1m" : ""; }
std::string_view Reset() { return UseColor() ? "\x1b[0m" : ""; }

}

export void ReportSuiteStart(std::string_view suite_name) {
  std::println("");
  std::println(" {}{}{}", Bold(), suite_name, Reset());
}

export void ReportTestResult(const TestResult& result) {
  if (result.Passed()) {
    std::println("   {}✓{} {}", Green(), Reset(), result.name);
    return;
  }

  std::println("   {}✗{} {}", Red(), Reset(), result.name);
  for (const Failure& failure : result.failures) {
    std::println("      {}:{}", failure.location.file_name(),
                 failure.location.line());
    std::println("      {}", failure.message);
  }
  if (result.aborted) {
    std::println("      (test aborted by a failed Require)");
  }
}

export void ReportSummary(int passed, int failed, std::chrono::nanoseconds total) {
  const double milliseconds =
      std::chrono::duration<double, std::milli>(total).count();
  const std::string_view color = failed == 0 ? Green() : Red();
  std::println("");
  std::println("{}{}{} passed, {} failed, {} total ({:.2f} ms)", Bold(), color,
               passed, failed, passed + failed, milliseconds);
  std::print("{}", Reset());
}

}
