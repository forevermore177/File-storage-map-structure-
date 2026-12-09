#include <iostream>
#include <string>
#include <vector>

#include "../include/block.h"
#include "../include/tokens.h"

void insert_idx(const char index[], int value);
void delete_idx(const char index[], int value);
void find_idx(const char index[]);

int main() {
  std::string number;
  std::getline(std::cin, number);
  int n = std::stoi(number);
  for (int i = 0; i < n; i++) {
    std::vector<std::string> tokens = tokenizer();
    if (tokens[0] == "insert") {
      char ch[Slen];
      stoc(tokens[1], ch);
      insert_idx(ch, std::stoi(tokens[2]));
    }
    else if (tokens[0] == "delete") {
      char ch[Slen];
      stoc(tokens[1], ch);
      delete_idx(ch, std::stoi(tokens[2]));
    }
    else {
      char ch[Slen];
      stoc(tokens[1], ch);
      find_idx(ch);
    }
  }
}

void insert_idx(const char index[], int value) {
  if (read_cnt() == 0) {
    init_({index, value});
  }
  else {
    long search_ans = bin_search(index, cmp_insert);
    insert_mid(search_ans, {index, value});
  }
}
void find_idx(const char index[]) {
  long search_beg = bin_search(index, cmp_find);
  long search_end = bin_search(index, cmp_insert);
  find_read(search_beg, search_end, index);
}
void delete_idx(const char index[], int value) {
  long search_beg = bin_search(index, cmp_find);
  long search_end = bin_search(index, cmp_insert);
  delete_all(search_beg, search_end, {index, value});
}