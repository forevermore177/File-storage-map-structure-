#include "../include/tokens.h"

#include <iostream>
#include <sstream>

std::vector<std::string> tokenizer() {
  std::string line;
  getline(std::cin, line);

  std::vector<std::string> tokens;
  std::string token;
  std::istringstream iss(line);
  while (iss >> token) {
    tokens.push_back(token);
  }
  return tokens;
}