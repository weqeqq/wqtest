
module;

#include <concepts>
#include <exception>
#include <source_location>
#include <string>
#include <string_view>
#include <utility>

export module weqeqq.test:assertion;

import :matcher;
import :pretty;
import :result;

namespace weqeqq::test {

export struct RequireAborted {};

export inline TestResult*& CurrentSink() {
  static thread_local TestResult* sink = nullptr;
  return sink;
}

export class AssertionStream {
 public:
  AssertionStream(Failure* failure, bool abort_on_failure)
      : failure_(failure),
        abort_(abort_on_failure && failure != nullptr),
        uncaught_at_birth_(std::uncaught_exceptions()) {}

  AssertionStream(const AssertionStream&) = delete;
  AssertionStream& operator=(const AssertionStream&) = delete;

  ~AssertionStream() noexcept(false) {
    if (abort_ && std::uncaught_exceptions() == uncaught_at_birth_) {
      throw RequireAborted{};
    }
  }

  template <class T>
  AssertionStream& operator<<(const T& value) {
    if (failure_ != nullptr) {
      if (!has_context_) {
        failure_->message += " — ";
        has_context_ = true;
      }
      if constexpr (std::convertible_to<const T&, std::string_view>) {
        failure_->message += std::string_view(value);
      } else {
        failure_->message += ToString(value);
      }
    }
    return *this;
  }

 private:
  Failure* failure_;
  bool abort_;
  bool has_context_ = false;
  int uncaught_at_birth_;
};

namespace internal {

inline AssertionStream MakeStream(bool ok, std::string message, bool abort,
                                  std::source_location location) {
  if (ok) {
    return AssertionStream{nullptr, false};
  }
  TestResult* sink = CurrentSink();
  if (sink == nullptr) {
    return AssertionStream{nullptr, abort};
  }
  sink->failures.push_back(Failure{std::move(message), location});
  return AssertionStream{&sink->failures.back(), abort};
}

inline std::string Describe(const MatchOutcome& outcome) {
  return "expected " + outcome.expected + ", but was " + outcome.actual;
}

}

export template <class A, IsMatcher M>
AssertionStream Expect(const A& actual, const M& matcher,
    std::source_location location = std::source_location::current()) {
  const internal::MatchOutcome outcome = matcher.Match(actual);
  return internal::MakeStream(outcome.ok, internal::Describe(outcome),
                              false, location);
}

export inline AssertionStream Expect(bool condition,
    std::source_location location = std::source_location::current()) {
  return internal::MakeStream(condition, "expected condition to be true",
                              false, location);
}

export template <class A, IsMatcher M>
AssertionStream Require(const A& actual, const M& matcher,
    std::source_location location = std::source_location::current()) {
  const internal::MatchOutcome outcome = matcher.Match(actual);
  return internal::MakeStream(outcome.ok, internal::Describe(outcome),
                              true, location);
}

export inline AssertionStream Require(bool condition,
    std::source_location location = std::source_location::current()) {
  return internal::MakeStream(condition, "expected condition to be true",
                              true, location);
}

}
