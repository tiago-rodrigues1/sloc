#ifndef PARSER_HPP
#define PARSER_HPP

#include <cstdint>
#include <string>
#include <unordered_map>

#include "sloc_definitions.hpp"

enum sloc_states_e : std::uint8_t {
  NEUTRAL = 0,
  COMMENT_BLOCK,
  DOC_BLOCK,
  LITERAL,
  SINGLE_LINE_CODE,
  SINGLE_LINE_COMMENT,
  SINGLE_LINE_DOC
};

enum sloc_tokens_e : std::uint8_t {
  SL_DOC = 0,
  SL_COM,
  BLK_DOC,
  BLK_COM,
  BLK_END,
  LITERAL_START,
  LITERAL_END,
  NEW_LINE,
  CODE
};

class Parser {
private:
  static sloc_states_e current_state;
  static std::string line;
  const static std::unordered_map<std::string, sloc_tokens_e> tokens_map;

  Parser() {};

  static void update_state(sloc_states_e new_state);
  static void parse_line(LineCounter& line_counter);
  static sloc_tokens_e get_token(const std::string& line_substring);
  static void count_persistent_states(LineCounter& line_counter);
public:
  static LineCounter parse(const std::string& file_line);
};

#endif