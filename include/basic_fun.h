#ifndef _basic_fun_h
#define _basic_fun_h

#include <fstream>
#include <iostream>
constexpr int Slen = 65;
class idx_loc {
public:
  char idx[Slen];
  long location;
  idx_loc() {
  }
  idx_loc(char ch[], const long &l) : location(l) {
    for (int i = 0; i < Slen; i++) {
      idx[i] = ch[i];
    }
  }
};
void stoc(const std::string &s, char ch[]);
std::string ctos(const char ch[]);
bool cmp_insert(const char idx[], const char b[]);
bool cmp_find(const char idx[], const char b[]);
long bin_search(const char idx[], bool (*f)(const char idx[], const char b[]), int cnt);
#endif