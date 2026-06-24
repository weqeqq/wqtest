# weqeqq.test

Macro-free C++23 testing framework on modules. One import, no macros.

## Requirements

clang (C++23 modules), xmake, ninja.

## Install

Add the repository once in your project's `xmake.lua`:

```lua
add_repositories("weqeqq-repo https://github.com/weqeqq/xmake-repo.git")
```

Then require it like any other package:

```lua
add_requires("weqeqq.test")
```

The package has two components — `core` (the framework, the default) and `main`
(a ready `main()`, like `gtest_main`):

```lua
-- framework only (you write your own main):
target("my_tests")
    set_kind("binary")
    add_packages("weqeqq.test")

-- framework + provided main:
target("my_tests")
    set_kind("binary")
    add_packages("weqeqq.test", {components = {"core", "main"}})
    add_files("my_tests.cpp")
```

The first `xmake` build fetches and builds the package automatically.

## Use

```cpp
import weqeqq.test;

#include <vector>

namespace {
using namespace weqeqq::test;

const Suite kMath("math", [] {
  Test("adds", [] { Expect(2 + 2, Eq(4)); });
  Test("throws", [] {
    Expect([] { throw std::runtime_error("x"); }, Throws<std::runtime_error>());
  });
});

const Suite kFixture("vector", [] {
  static std::vector<int> v;
  BeforeEach([] { v = {1, 2, 3}; });

  Test("size", [] { Expect(v.size(), Eq(std::size_t{3})); });
  Test("contains", [] { Expect(v, Contains(2)); });
});
}
```

Build and run (see [Install](#install) for wiring the package and `main`):

```sh
xmake && xmake run my_tests
```

## API

- **Register**: `Suite("name", []{ ... })`, `Test("name", []{ ... })`.
- **Fixtures**: `BeforeEach([]{ ... })`, `AfterEach([]{ ... })`.
- **Assert**: `Expect(actual, matcher)` (soft), `Require(actual, matcher)` (hard).
  Bool forms `Expect(cond)` / `Require(cond)`. Add context with `<< "..."`.
- **Matchers**: `Eq Ne Lt Le Gt Ge IsTrue IsFalse IsNull NotNull Near HasValue
  Optional Contains Throws<E> NoThrows`.
