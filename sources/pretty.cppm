module;

#include <concepts>
#include <cstddef>
#include <format>
#include <optional>
#include <ranges>
#include <sstream>
#include <string>
#include <string_view>
#include <tuple>
#include <type_traits>
#include <typeinfo>
#include <utility>

export module weqeqq.test:pretty;

namespace weqeqq::test {

export template <class T>
std::string ToString(const T& value);

namespace internal {

template <class T>
struct IsOptional : std::false_type {};
template <class U>
struct IsOptional<std::optional<U>> : std::true_type {};

template <class T>
concept OptionalLike = IsOptional<std::remove_cvref_t<T>>::value;

template <class T>
struct IsTupleLike : std::false_type {};
template <class... Ts>
struct IsTupleLike<std::tuple<Ts...>> : std::true_type {};
template <class A, class B>
struct IsTupleLike<std::pair<A, B>> : std::true_type {};

template <class T>
concept TupleLike = IsTupleLike<std::remove_cvref_t<T>>::value;

template <class T>
concept StringLike = std::convertible_to<const T&, std::string_view>;

template <class T>
concept RangeLike = std::ranges::input_range<T> && !StringLike<T>;

template <class T>
concept Streamable = requires(std::ostream& os, const T& v) {
  { os << v } -> std::same_as<std::ostream&>;
};

template <class Tuple, std::size_t... Is>
std::string JoinTuple(const Tuple& tuple, std::index_sequence<Is...>) {
  std::string out = "(";
  std::size_t index = 0;
  const std::size_t last = sizeof...(Is);
  ((out += ToString(std::get<Is>(tuple)), out += (++index < last ? ", " : "")),
   ...);
  return out + ")";
}

inline std::string QuoteString(std::string_view text) {
  std::string out = "\"";
  for (const char ch : text) {
    switch (ch) {
      case '"':
        out += "\\\"";
        break;
      case '\\':
        out += "\\\\";
        break;
      case '\n':
        out += "\\n";
        break;
      case '\t':
        out += "\\t";
        break;
      case '\r':
        out += "\\r";
        break;
      default:
        out += ch;
    }
  }
  return out + "\"";
}

}  // namespace internal

export template <class T>
std::string ToString(const T& value) {
  using U = std::remove_cvref_t<T>;
  if constexpr (std::same_as<U, bool>) {
    return value ? "true" : "false";
  } else if constexpr (std::same_as<U, char>) {
    return std::string("'") + value + "'";
  } else if constexpr (internal::StringLike<U>) {
    return internal::QuoteString(std::string_view(value));
  } else if constexpr (std::is_arithmetic_v<U>) {
    return std::format("{}", value);
  } else if constexpr (std::same_as<U, std::nullptr_t>) {
    return "nullptr";
  } else if constexpr (std::is_pointer_v<U>) {
    if (value == nullptr) {
      return "nullptr";
    }
    return std::format("{}", static_cast<const void*>(value));
  } else if constexpr (internal::OptionalLike<U>) {
    if (!value.has_value()) {
      return "nullopt";
    }
    return "optional(" + ToString(*value) + ")";
  } else if constexpr (internal::TupleLike<U>) {
    return internal::JoinTuple(
        value, std::make_index_sequence<std::tuple_size_v<U>>{});
  } else if constexpr (internal::RangeLike<U>) {
    std::string out = "[";
    bool first = true;
    for (const auto& element : value) {
      if (!first) {
        out += ", ";
      }
      first = false;
      out += ToString(element);
    }
    return out + "]";
  } else if constexpr (std::formattable<U, char>) {
    return std::format("{}", value);
  } else if constexpr (internal::Streamable<U>) {
    std::ostringstream stream;
    stream << value;
    return stream.str();
  } else {
    return std::string("<") + typeid(U).name() + ">";
  }
}

}  // namespace weqeqq::test
