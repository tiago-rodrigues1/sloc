#include "parser.hpp"

#include <iostream>

sloc_states_e Parser::current_state = NEUTRAL;
LineCounter Parser::line_counter;
std::string Parser::line = "";

const std::unordered_map<std::string, sloc_tokens_e> Parser::tokens_map = {
  { "/**", sloc_tokens_e::BLK_DOC },
  { "/*!", sloc_tokens_e::BLK_DOC },
  { "///", sloc_tokens_e::SL_DOC },
  { "//!", sloc_tokens_e::SL_DOC },
  { "/*", sloc_tokens_e::BLK_COM },
  { "//", sloc_tokens_e::SL_COM },
  { "*/", sloc_tokens_e::BLK_END },
  { "\n", sloc_tokens_e::NEW_LINE } 
};

void Parser::update_state(sloc_states_e new_state) {
  current_state = new_state;
}

std::string token_to_string(sloc_tokens_e token) {
    switch (token) {
        case SL_DOC: return "SL_DOC";
        case SL_COM: return "SL_COM";
        case BLK_DOC: return "BLK_DOC";
        case BLK_COM: return "BLK_COM";
        case BLK_END: return "BLK_END";
        case LITERAL_START: return "LITERAL_START";
        case LITERAL_END: return "LITERAL_END";
        case NEW_LINE: return "NEW_LINE";
        case CODE: return "CODE";
        default: return "UNKNOWN_TOKEN";
    }
}

sloc_tokens_e Parser::get_token(const std::string& line_substring) {
  const auto it { tokens_map.find(line_substring) };

  if (it != tokens_map.end()) {
    return it->second;
  }

  if (line_substring == "\"") {
    return current_state == sloc_states_e::NEUTRAL ? sloc_tokens_e::LITERAL_START : sloc_tokens_e::LITERAL_END;
  }
  
  return sloc_tokens_e::CODE;
}

bool Parser::check_for_comment() {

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
      line_counter.n_doc_comments = 1;
      is_any_comment = true;
      i += 2;

      continue;
    } 

    subStr = line.substr(i, 2);

    if (subStr == "//") {
      update_state(NEUTRAL);
      line_counter.n_comments += 1;
      is_any_comment = true;
      break;
    }

    if (subStr == "/*") {
      update_state(COMMENT_BLOCK);
      line_counter.n_comments = 1;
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
      line_counter.n_loc = 1;
    }
  }

  return is_any_comment;
}

LineCounter Parser::parse(const std::string& L) {
  LineCounter line_counter{0};
  line = L;

  bool is_any_comment = check_for_comment();

  // Adds in LOC if the line isn't a comment
  if (!is_any_comment && current_state != DOC_BLOCK && current_state != COMMENT_BLOCK) {
    update_state(NEUTRAL);
    line_counter.n_loc = 1;
  }

  if (current_state == DOC_BLOCK) {
    line_counter.n_doc_comments++;
  } else if (current_state == COMMENT_BLOCK) {
    line_counter.n_comments++;
  }

  return line_counter;
}
