#include <unordered_map>

#include <iostream>

#include "parser.hpp"

Parser::Parser() : currentState(sloc_states_e::NEUTRAL) {}

bool Parser::updateState(sloc_states_e newState) {
  if (newState == currentState) {
    return false;
  }

  currentState = newState;

  return true;
}


bool Parser::checks(const std::string& line, SlocCounter& sc) {

  bool is_any_comment{ false };
  for (size_t i{ 0 }; i < line.size(); ++i) {

    if (line[i] == '"' && currentState != LITERAL) {
      updateState(sloc_states_e::LITERAL);
      i += 1;
      continue;
    }

    if (line[i] == '"' && currentState == LITERAL) {
      updateState(sloc_states_e::SINGLE_LINE_CODE);
      i += 1;
      continue;
    }

    if (currentState == LITERAL) {
      continue;
    }

    std::string subsStr3{ line.substr(i, 3) };

    if (subsStr3 == "/**" || subsStr3 == "/*!") {
      updateState(sloc_states_e::DOC_BLOCK);
      sc.n_doc_comments++;
      is_any_comment = true;
      i += 2;

      continue;
    }

    std::string subsStr2 = line.substr(i, 2);

    if (subsStr2 == "*/") {
      updateState(sloc_states_e::NEUTRAL);
      is_any_comment = true;
      i += 1;
      continue;
    }

    if (subsStr2 == "//") {
      updateState(sloc_states_e::NEUTRAL);
      sc.n_comments += 1;
      is_any_comment = true;
      break;
    }
  }

  return is_any_comment;
}

SlocCounter Parser::parse(const std::string& line) {
  SlocCounter sc;

  bool is_any_comment = checks(line, sc);

  // Contagem de linha de código se não for comentário
  if (!is_any_comment && currentState != DOC_BLOCK) {
    updateState(sloc_states_e::SINGLE_LINE_CODE);
    sc.n_loc++;
    std::cout << line << '\n';
  }

  if (currentState == DOC_BLOCK) {
    sc.n_doc_comments++;
  }
  return sc;
}
