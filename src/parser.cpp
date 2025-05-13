#include "parser.hpp"

#include <iostream>

sloc_states_e Parser::current_state = NEUTRAL;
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

void Parser::count_persistent_states(LineCounter& line_counter) {
  if (current_state == sloc_states_e::DOC_BLOCK) {
    line_counter.n_doc_comments = 1;
  } else if (current_state == sloc_states_e::COMMENT_BLOCK) {
    line_counter.n_comments = 1;
  } else if (current_state == sloc_states_e::LITERAL) {
    line_counter.n_loc = 1;
  }
}

void Parser::parse_line(LineCounter& line_counter) {

  if (line.size() == 0) {
    line_counter.n_blank = 1;
    return;
  }

  bool is_any_comment{ false };
  for (size_t i{ 0 }; i < line.size(); ++i) {

    if (current_state == sloc_states_e::LITERAL) {
      continue;
    }

    std::string line_substring{ line.substr(i, 3) };
    sloc_tokens_e token { get_token(line_substring) };

    if (token == sloc_tokens_e::BLK_DOC) {
      update_state(sloc_states_e::DOC_BLOCK);
      line_counter.n_doc_comments = 1;

      is_any_comment = true;

      i += 2;
      continue;
    } else if (token == sloc_tokens_e::SL_DOC) {
      update_state(NEUTRAL);
      line_counter.n_doc_comments = 1;

      is_any_comment = true;

      break;
    }

    line_substring = line.substr(i, 2);
    token = get_token(line_substring);

    if (token == sloc_tokens_e::BLK_COM) {
      update_state(sloc_states_e::COMMENT_BLOCK);
      line_counter.n_comments = 1;

      is_any_comment = true;

      i += 1;
      continue;
    } else if (token == sloc_tokens_e::BLK_END) {
      update_state(sloc_states_e::NEUTRAL);
      
      is_any_comment = true;

      i += 1;
      continue;
    } else if (token == sloc_tokens_e::SL_COM) {
      update_state(sloc_states_e::NEUTRAL);
      line_counter.n_comments = 1;

      is_any_comment = true;

      break;
    }

    line_substring = line.substr(i, 1);
    token = get_token(line_substring);

    if (token == sloc_tokens_e::LITERAL_START) {
      update_state(sloc_states_e::LITERAL);

      is_any_comment = false;

      continue;
    } else if (token == sloc_tokens_e::LITERAL_END) {
      update_state(sloc_states_e::NEUTRAL);

      is_any_comment = false;

      continue;
    }

    is_any_comment = false;
    
    if (current_state == NEUTRAL || current_state == LITERAL) {
      line_counter.n_loc = 1;
    }
  }

  if (!is_any_comment && current_state != sloc_states_e::DOC_BLOCK && current_state != sloc_states_e::COMMENT_BLOCK) {
    update_state(sloc_states_e::NEUTRAL);
    line_counter.n_loc = 1;
  }
}

LineCounter Parser::parse(const std::string& file_line) {
  LineCounter line_counter;
  line = file_line;

  count_persistent_states(line_counter);
  parse_line(line_counter);

  

  return line_counter;
}
