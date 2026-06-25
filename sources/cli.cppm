module;

#include <string>

export module weqeqq.test:cli;

import weqeqq.cli;
import :runner;

namespace weqeqq::test {

export int Run(int argc, char** argv) {
  using namespace weqeqq::cli;

  App app("wqtest");
  app.Version("0.1.0").Description("weqeqq.test runner.");

  std::string filter;
  bool bail = false;
  bool list = false;

  app.AddOption<std::string>("filter", &filter)
      .Short('f')
      .Metavar("PATTERN")
      .Help("Run only suites/tests whose name contains PATTERN.");
  app.AddFlag("bail", &bail)
      .Short('b')
      .Help("Stop on the first failing test.");
  app.AddFlag("list", &list)
      .Short('l')
      .Help("List suites and tests, then exit.");

  app.Callback([&] {
    return RunTests(RunOptions{filter, bail, list});
  });

  return app.Run(argc, argv);
}

}  // namespace weqeqq::test
