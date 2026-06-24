
module;

#include <algorithm>
#include <cmath>
#include <concepts>
#include <exception>
#include <ranges>
#include <string>
#include <typeinfo>

export module weqeqq.test:matcher;

import :pretty;

namespace weqeqq::test {

namespace internal {

export struct MatchOutcome {
  bool ok = false;
  std::string expected;
  std::string actual;
};

struct MatcherTag {};

}

export struct Matcher : internal::MatcherTag {};

export template <class T>
concept IsMatcher = std::derived_from<std::remove_cvref_t<T>, Matcher>;

namespace internal {

enum class Comparison { kEq, kNe, kLt, kLe, kGt, kGe };

constexpr std::string_view Symbol(Comparison cmp) {
  switch (cmp) {
    case Comparison::kEq:
      return "== ";
    case Comparison::kNe:
      return "!= ";
    case Comparison::kLt:
      return "< ";
    case Comparison::kLe:
      return "<= ";
    case Comparison::kGt:
      return "> ";
    case Comparison::kGe:
      return ">= ";
  }
  return "?";
}

template <class Expected, Comparison kCmp>
struct CompareMatcher : ::weqeqq::test::Matcher {
  Expected expected;

  template <class A>
  MatchOutcome Match(const A& actual) const {
    bool ok = false;
    if constexpr (kCmp == Comparison::kEq) {
      ok = (actual == expected);
    } else if constexpr (kCmp == Comparison::kNe) {
      ok = (actual != expected);
    } else if constexpr (kCmp == Comparison::kLt) {
      ok = (actual < expected);
    } else if constexpr (kCmp == Comparison::kLe) {
      ok = (actual <= expected);
    } else if constexpr (kCmp == Comparison::kGt) {
      ok = (actual > expected);
    } else {
      ok = (actual >= expected);
    }
    return {ok, std::string(Symbol(kCmp)) + ToString(expected),
            ToString(actual)};
  }
};

}

export template <class T>
auto Eq(T expected) {
  return internal::CompareMatcher<T, internal::Comparison::kEq>{{}, std::move(expected)};
}
export template <class T>
auto Ne(T expected) {
  return internal::CompareMatcher<T, internal::Comparison::kNe>{{}, std::move(expected)};
}
export template <class T>
auto Lt(T expected) {
  return internal::CompareMatcher<T, internal::Comparison::kLt>{{}, std::move(expected)};
}
export template <class T>
auto Le(T expected) {
  return internal::CompareMatcher<T, internal::Comparison::kLe>{{}, std::move(expected)};
}
export template <class T>
auto Gt(T expected) {
  return internal::CompareMatcher<T, internal::Comparison::kGt>{{}, std::move(expected)};
}
export template <class T>
auto Ge(T expected) {
  return internal::CompareMatcher<T, internal::Comparison::kGe>{{}, std::move(expected)};
}

namespace internal {

struct BoolMatcher : ::weqeqq::test::Matcher {
  bool wanted;
  template <class A>
  MatchOutcome Match(const A& actual) const {
    const bool value = static_cast<bool>(actual);
    return {value == wanted, wanted ? "true" : "false", ToString(value)};
  }
};

struct NullMatcher : ::weqeqq::test::Matcher {
  bool wanted_null;
  template <class A>
  MatchOutcome Match(const A& actual) const {
    const bool is_null = (actual == nullptr);
    return {is_null == wanted_null, wanted_null ? "nullptr" : "not nullptr",
            ToString(actual)};
  }
};

}

export inline auto IsTrue() { return internal::BoolMatcher{{}, true}; }
export inline auto IsFalse() { return internal::BoolMatcher{{}, false}; }
export inline auto IsNull() { return internal::NullMatcher{{}, true}; }
export inline auto NotNull() { return internal::NullMatcher{{}, false}; }

namespace internal {

template <class Expected, class Eps>
struct NearMatcher : ::weqeqq::test::Matcher {
  Expected expected;
  Eps epsilon;
  template <class A>
  MatchOutcome Match(const A& actual) const {
    const auto diff = actual > expected ? actual - expected : expected - actual;
    return {static_cast<double>(diff) <= static_cast<double>(epsilon),
            ToString(expected) + " (+-" + ToString(epsilon) + ")",
            ToString(actual)};
  }
};

}

export template <class T, class Eps>
auto Near(T expected, Eps epsilon) {
  return internal::NearMatcher<T, Eps>{{}, std::move(expected), std::move(epsilon)};
}

namespace internal {

struct HasValueMatcher : ::weqeqq::test::Matcher {
  template <class A>
  MatchOutcome Match(const A& actual) const {
    return {actual.has_value(), "a value", ToString(actual)};
  }
};

template <class Expected>
struct OptionalMatcher : ::weqeqq::test::Matcher {
  Expected expected;
  template <class A>
  MatchOutcome Match(const A& actual) const {
    const bool ok = actual.has_value() && *actual == expected;
    return {ok, "optional(" + ToString(expected) + ")", ToString(actual)};
  }
};

}

export inline auto HasValue() { return internal::HasValueMatcher{}; }
export template <class T>
auto Optional(T expected) {
  return internal::OptionalMatcher<T>{{}, std::move(expected)};
}

namespace internal {

template <class Element>
struct ContainsMatcher : ::weqeqq::test::Matcher {
  Element element;
  template <class A>
  MatchOutcome Match(const A& actual) const {
    const bool ok = std::ranges::find(actual, element) != std::ranges::end(actual);
    return {ok, "a container containing " + ToString(element), ToString(actual)};
  }
};

}

export template <class T>
auto Contains(T element) {
  return internal::ContainsMatcher<T>{{}, std::move(element)};
}

namespace internal {

template <class Exception>
struct ThrowsMatcher : ::weqeqq::test::Matcher {
  template <class Callable>
  MatchOutcome Match(const Callable& callable) const {
    const std::string wanted =
        std::string("throws ") + typeid(Exception).name();
    try {
      callable();
    } catch (const Exception&) {
      return {true, wanted, "threw the expected exception"};
    } catch (const std::exception& other) {
      return {false, wanted,
              std::string("threw std::exception: ") + other.what()};
    } catch (...) {
      return {false, wanted, "threw an unrelated exception"};
    }
    return {false, wanted, "did not throw"};
  }
};

struct NoThrowMatcher : ::weqeqq::test::Matcher {
  template <class Callable>
  MatchOutcome Match(const Callable& callable) const {
    try {
      callable();
    } catch (const std::exception& other) {
      return {false, "no exception",
              std::string("threw std::exception: ") + other.what()};
    } catch (...) {
      return {false, "no exception", "threw an exception"};
    }
    return {true, "no exception", "did not throw"};
  }
};

}

export template <class Exception>
auto Throws() {
  return internal::ThrowsMatcher<Exception>{};
}
export inline auto NoThrows() { return internal::NoThrowMatcher{}; }

}
