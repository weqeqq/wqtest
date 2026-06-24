
module;

#include <cassert>
#include <functional>
#include <source_location>
#include <string>
#include <utility>
#include <vector>

export module weqeqq.test:registry;

namespace weqeqq::test {

export struct TestCase {
  std::string name;
  std::function<void()> body;
  std::source_location location;
};

export struct SuiteData {
  std::string name;
  std::vector<TestCase> tests;
  std::vector<std::function<void()>> before_each;
  std::vector<std::function<void()>> after_each;
};

export class Registry {
 public:
  static Registry& Instance() {
    static Registry registry;
    return registry;
  }

  void Add(SuiteData suite) { suites_.push_back(std::move(suite)); }
  const std::vector<SuiteData>& Suites() const { return suites_; }

 private:
  Registry() = default;
  std::vector<SuiteData> suites_;
};

export inline SuiteData*& CurrentBuilder() {
  static thread_local SuiteData* builder = nullptr;
  return builder;
}

export inline void Test(
    std::string name, std::function<void()> body,
    std::source_location location = std::source_location::current()) {
  SuiteData* builder = CurrentBuilder();
  assert(builder != nullptr && "Test() must be called inside a Suite");
  builder->tests.push_back(
      TestCase{std::move(name), std::move(body), location});
}

export inline void BeforeEach(std::function<void()> hook) {
  SuiteData* builder = CurrentBuilder();
  assert(builder != nullptr && "BeforeEach() must be called inside a Suite");
  builder->before_each.push_back(std::move(hook));
}

export inline void AfterEach(std::function<void()> hook) {
  SuiteData* builder = CurrentBuilder();
  assert(builder != nullptr && "AfterEach() must be called inside a Suite");
  builder->after_each.push_back(std::move(hook));
}

export class Suite {
 public:
  Suite(std::string name, const std::function<void()>& build) {
    SuiteData data;
    data.name = std::move(name);

    SuiteData* previous = CurrentBuilder();
    CurrentBuilder() = &data;
    build();
    CurrentBuilder() = previous;

    Registry::Instance().Add(std::move(data));
  }
};

}
