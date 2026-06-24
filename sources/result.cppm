module;

#include <source_location>
#include <string>
#include <vector>

export module weqeqq.test:result;

namespace weqeqq::test {

export struct Failure {
  std::string message;
  std::source_location location;
};

export struct TestResult {
  std::string name;
  std::vector<Failure> failures;
  bool aborted = false;

  bool Passed() const { return failures.empty(); }
};

}
