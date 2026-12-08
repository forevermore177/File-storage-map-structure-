#include "../include/tokens.h"

#include <ios>
#include <iostream>
#include <sstream>

std::vector<std::string> tokenizer() {
  std::cin.tie(nullptr);
  std::ios::sync_with_stdio(false);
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