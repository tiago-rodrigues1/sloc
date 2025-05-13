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
  static LineCounter line_counter;

  Parser() {};

  static void update_state(sloc_states_e newState);
  static bool check_for_comment();
  static sloc_tokens_e get_token(const std::string& line_substring);
public:
  static LineCounter parse(const std::string& L);
};

#endif