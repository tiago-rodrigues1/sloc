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

// void Parser::count(SlocCounter& sc) {
// 	switch (currentState) {
// 	case sloc_states_e::DOC_BLOCK:
// 		sc.n_doc_comments++;
// 		break;
	
// 	default:
// 		break;
// 	}
// }

SlocCounter Parser::parse(const std::string& line) {
	SlocCounter sc;
	
	std::cout << line << '\n';

	switch (currentState) {
		case sloc_states_e::DOC_BLOCK:
			sc.n_doc_comments++;
			break;
		default:
			break;
	}

	for (size_t i { 0 }; i < line.size(); ++i) {
		if (currentState != sloc_states_e::LITERAL) {
			std::string subsStr { line.substr(i, 3) };

			if (subsStr == "/**" or subsStr == "/*!") {
				updateState(sloc_states_e::DOC_BLOCK);

				sc.n_doc_comments = 1;
				i += 2;

				continue;
			}

			subsStr = line.substr(i, 2);

			if (subsStr == "*/") {
				updateState(sloc_states_e::SINGLE_LINE_CODE);

				sc.n_loc = 1;
				i += 1;

				continue;
			}
		}
	}

	return sc;
}

// bool StateManager::triggerUpdateState(const std::string& str) {
// 	const static std::unordered_map<std::string, sloc_states_e> stateTriggers{
// 		{ "/**", sloc_states_e::DOC_BLOCK },
// 		{ "/*!", sloc_states_e::DOC_BLOCK },
// 		{ "///", sloc_states_e::SINGLE_LINE_DOC },
// 		{ "//!", sloc_states_e::SINGLE_LINE_DOC },
// 		{}

// 	};
// }
