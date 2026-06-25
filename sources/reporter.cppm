module;

#include <chrono>
#include <cstdio>
#include <string>
#include <string_view>
#include <vector>

export module weqeqq.test:reporter;

import weqeqq.terminal;
import :registry;
import :result;

namespace weqeqq::test {
namespace {

namespace term = weqeqq::terminal;

term::Console& Out() {
  static term::Console console;
  return console;
}

term::Style StyleOf(std::string_view def) { return term::Style::Parse(def); }

void PrintGlyphLine(std::string_view glyph, std::string_view glyph_style,
                    std::string_view name, std::string_view name_style) {
  term::Text line;
  line.Append("  ");
  line.Append(std::string(glyph), StyleOf(glyph_style));
  line.Append(" ");
  line.Append(std::string(name), StyleOf(name_style));
  Out().Print(term::Renderable(line));
}

}  // namespace

export void ReportSuiteStart(std::string_view suite_name) {
  term::Console& out = Out();
  out.Print();

  term::Text title;
  title.Append(" " + std::string(suite_name) + " ", StyleOf("bold white"));

  term::Rule rule(std::move(title), StyleOf("bright_black"),
                  term::HAlign::kLeft);
  out.Print(term::Renderable(rule));
}

export void ReportListing(const std::vector<SuiteData>& suites) {
  for (const SuiteData& suite : suites) {
    ReportSuiteStart(suite.name);
    for (const TestCase& test : suite.tests) {
      PrintGlyphLine("•", "bright_black", test.name, "default");
    }
  }
}

export void ReportTestResult(const TestResult& result) {
  term::Console& out = Out();

  if (result.Passed()) {
    PrintGlyphLine("✓", "bold green", result.name, "default");
    return;
  }

  PrintGlyphLine("✗", "bold red", result.name, "bold red");

  term::Text body;
  bool first = true;
  for (const Failure& failure : result.failures) {
    if (!first) {
      body.Append("\n\n");
    }
    first = false;

    std::string location = std::string(failure.location.file_name()) + ":" +
                           std::to_string(failure.location.line());
    body.Append(location, StyleOf("dim italic"));
    body.Append("\n");
    body.Append(failure.message, StyleOf("default"));
  }
  if (result.aborted) {
    if (!first) {
      body.Append("\n\n");
    }
    body.Append("aborted by a failed Require", StyleOf("yellow"));
  }

  term::Panel panel(term::Renderable(body), term::kRounded);
  panel.WithBorderStyle(StyleOf("red"));
  panel.expand = false;

  term::Padding indented(term::Renderable(panel), 0, 0, 0, 4, {}, false);
  out.Print(term::Renderable(indented));
}

export void ReportSummary(int passed, int failed,
                          std::chrono::nanoseconds total) {
  term::Console& out = Out();
  const double milliseconds =
      std::chrono::duration<double, std::milli>(total).count();

  term::Text line;
  line.Append("  ");
  line.Append("✓ ", StyleOf("bold green"));
  line.Append(std::to_string(passed) + " passed", StyleOf("green"));
  line.Append("   ");
  line.Append("✗ ", failed == 0 ? StyleOf("dim") : StyleOf("bold red"));
  line.Append(std::to_string(failed) + " failed",
              failed == 0 ? StyleOf("dim") : StyleOf("red"));
  line.Append("   •   ", StyleOf("bright_black"));
  line.Append(std::to_string(passed + failed) + " total", StyleOf("default"));

  char buffer[32];
  std::snprintf(buffer, sizeof(buffer), "%.2f ms", milliseconds);
  line.Append("   •   ", StyleOf("bright_black"));
  line.Append(buffer, StyleOf("dim"));

  out.Print();
  out.Print(term::Renderable(line));
}

}  // namespace weqeqq::test
