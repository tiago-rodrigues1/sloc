#include <unordered_map>

#include "parser.hpp"

Parser::Parser() : current_state(NEUTRAL) {}

bool Parser::update_state(sloc_states_e new_state) {
  if (new_state == current_state) {
    return false;
  }

  current_state = new_state;

  return true;
}

bool Parser::check_for_comment(const std::string& line, LineCounter& lc) {

  bool is_any_comment{ false };
  for (size_t i{ 0 }; i < line.size(); ++i) {
    
    if (line[i] == '\"') {
      current_state == LITERAL ? update_state(NEUTRAL) : update_state(LITERAL);
      is_any_comment = false;
      continue;
    }

    if (current_state == LITERAL) {
      continue;
    }

    std::string subStr{ line.substr(i, 3) };

    if (subStr == "/**" or subStr == "/*!") {
      update_state(DOC_BLOCK);
      lc.n_doc_comments = 1;
      is_any_comment = true;
      i += 2;

      continue;
    } 

    subStr = line.substr(i, 2);

    if (subStr == "//") {
      update_state(NEUTRAL);
      lc.n_comments += 1;
      is_any_comment = true;
      break;
    }

    if (subStr == "/*") {
      update_state(COMMENT_BLOCK);
      lc.n_comments = 1;
      is_any_comment = true;
      i += 1;
      continue;
    }

     if (subStr == "*/") {
      update_state(NEUTRAL);
      is_any_comment = true;
      i += 1;
      continue;
    }

    is_any_comment = false;
    
    if (current_state == NEUTRAL || current_state == LITERAL) {
      lc.n_loc = 1;
    }
  }

  return is_any_comment;
}

LineCounter Parser::parse(const std::string& line) {
  LineCounter lc;

  bool is_any_comment = check_for_comment(line, lc);

  // Adds in LOC if the line isn't a comment
  if (!is_any_comment && current_state != DOC_BLOCK && current_state != COMMENT_BLOCK) {
    update_state(NEUTRAL);
    lc.n_loc = 1;
  }

  if (current_state == DOC_BLOCK) {
    lc.n_doc_comments++;
  } else if (current_state == COMMENT_BLOCK) {
    lc.n_comments++;
  }

  return lc;
}
