#include <unordered_map>

#include "parser.hpp"

Parser::Parser() : currentState(NEUTRAL) {}

bool Parser::updateState(sloc_states_e newState) {
  if (newState == currentState) {
    return false;
  }

  currentState = newState;

  return true;
}

bool Parser::checks(const std::string& line, LineCounter& lc) {

  bool is_any_comment{ false };
  for (size_t i{ 0 }; i < line.size(); ++i) {
    
    if (line[i] == '\"') {
      currentState == LITERAL ? updateState(NEUTRAL) : updateState(LITERAL);
      is_any_comment = false;
      continue;
    }

    if (currentState == LITERAL) {
      continue;
    }

    std::string subStr{ line.substr(i, 3) };

    if (subStr == "/**" or subStr == "/*!") {
      updateState(DOC_BLOCK);
      lc.n_doc_comments = 1;
      is_any_comment = true;
      i += 2;

      continue;
    } 

    subStr = line.substr(i, 2);

    if (subStr == "//") {
      updateState(NEUTRAL);
      lc.n_comments += 1;
      is_any_comment = true;
      break;
    }

    if (subStr == "/*") {
      updateState(COMMENT_BLOCK);
      lc.n_comments = 1;
      is_any_comment = true;
      i += 1;
      continue;
    }

     if (subStr == "*/") {
      updateState(NEUTRAL);
      is_any_comment = true;
      i += 1;
      continue;
    }

    is_any_comment = false;
    
    if (currentState == NEUTRAL || currentState == LITERAL) {
      lc.n_loc = 1;
    }
  }

  return is_any_comment;
}

LineCounter Parser::parse(const std::string& line) {
  LineCounter lc;

  bool is_any_comment = checks(line, lc);

  // Contagem de linha de código se não for comentário
  if (!is_any_comment && currentState != DOC_BLOCK && currentState != COMMENT_BLOCK) {
    updateState(NEUTRAL);
    lc.n_loc = 1;
  }

  if (currentState == DOC_BLOCK) {
    lc.n_doc_comments++;
  } else if (currentState == COMMENT_BLOCK) {
    lc.n_comments++;
  }

  return lc;
}
