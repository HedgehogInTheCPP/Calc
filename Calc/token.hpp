/*
 * Copyright 2023-present Elle Solomina, a.rainman on gmail point com
 */

#ifndef TOKEN_HPP
#define TOKEN_HPP

#include "identifiers.hpp"

namespace Calc {

enum class Issue : uint8_t {
  unparsable = 0,
  extraneous_input = 1,
  too_many_in_expression,
  expected_left_parenthesis,
  expected_right_parenthesis,
  incorrect_parameters_count,
  too_many_parameters,
  expected_number,
  expected_valid_expression,
  _count
};

constexpr static const auto issue_text = std::to_array<std::string_view>(
    {"unparsable", "extraneous input", "too many ^ in expression",
     "expected left parenthesis", "expected right parenthesis",
     "incorrect parameters count", "too many parameters", "expected number",
     "expected valid expression"});

static_assert(static_cast<size_t>(Issue::_count) == issue_text.size());

//---------------------------------------------------------------------------

/// @brief Maximum length of the issue text.
consteval auto calculate_issue_length_max() noexcept {
  uint8_t ret = 0;
  for (const auto &i : issue_text) {
    ret = std::max(ret, static_cast<uint8_t>(i.size()));
  }
  return ret;
}

/**
 * @brief Maximum length of the issue text,
 *        including the position and ": " prefix.
 */
constexpr uint8_t issue_length_max =
    2 + // text added by formatter
    std::numeric_limits<EquationPosition>::digits10 +
    calculate_issue_length_max();

//---------------------------------------------------------------------------

/// @brief Maximum length of the user input
constexpr EquationPosition user_input_max{128 * 1024};

/// @brief Maximum length of the Value type in the string representation.
constexpr uint8_t value_length_max{
    1 +                                        // sign
    1 +                                        // point
    std::numeric_limits<Value>::max_digits10 + // subnormals numbers
    1 +                                        // exponent symbol
    1 +                                        // sign of exponent
    exponent_precision};                       // exponent numbers

/// @brief Stack type for result formatting.
using Result = std::array<char,
#ifdef CALC_TESTS_ENABLED
                          1024
#else
                          std::max(value_length_max, issue_length_max /*,
                              static_cast<uint8_t>(zmij::double_buffer_size)*/) +
                              1 /*potencial C terminator in the system API*/
#endif
                          >;

//---------------------------------------------------------------------------

struct Token {
  // potential maximum count after parsing?
  // 2^16/(1+1) = 32768 or 2^16/(1+1)-1-1 = 32766
  enum class Type : uint8_t {
    // https://en.cppreference.com/w/cpp/language/ascii
    RESULT = 0x00,
#ifdef CALC_USED_SEPARATOR
    SEPARATOR = ' ',
#endif
    ADDITION = '+',
    SUBSTRACTION = '-',

    MULTIPLICATION = '*',
    DIVISION = '/',

    POWER = '^',

    LEFT_PARENTHESIS = '(',
    RIGHT_PARENTHESIS = ')',

    COMA = ',',

    NUMBER = '0',

    FUNCTION = 'A',

    CONSTANT = '_',

    ISSUE = 0x7F,
  };

  union {
    /// If token is a number this is the value of it.
    [[no_unique_address]] Value number [[indeterminate]];

    /// If token is a function or a constant, there is a pointer to it.
    [[no_unique_address]] Identifiers::map::const_pointer identifier
        [[indeterminate]];

    /// If token is an error, there is an index of the message for it.
    [[no_unique_address]] Issue index [[indeterminate]];
  };

  /// Position of this token in the input string.
  [[no_unique_address]] EquationPosition position [[indeterminate]];

  /// Type of this token.
  [[no_unique_address]] Type type [[indeterminate]];

  constexpr inline Token(const Type t) noexcept : type(t) {}

  constexpr inline Token() noexcept { /*no init here!*/ };
};

/**
 * Report a new issue.
 */
constexpr inline void issue(Token &current, const Issue index) noexcept {
  current.type = Token::Type::ISSUE;
  current.index = index;
}
} // namespace Calc

#endif
