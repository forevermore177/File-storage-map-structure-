#include "../include/basic_fun.h"

#include <cstring>

#include "../include/block.h"
void stoc(const std::string &s, char ch[]) {
  for (int i = 0; i < s.size(); i++) {
    ch[i] = s[i];
  }
  for (int i = s.size(); i < Slen; i++) {
    ch[i] = '\0';
  }
}
std::string ctos(const char ch[]) {
  std::string ans = "";
  for (int i = 0; i < Slen; i++) {
    if (ch[i] == '\0') {
      break;
    }
    ans += ch[i];
  }
  return ans;
}
bool cmp_insert(const char idx[], const char b[]) {
  return strcmp(idx, b) >= 0;
}
bool cmp_find(const char idx[], const char b[]) {
  return strcmp(idx, b) > 0;  // 返回第一个可能包含目标idx的位置
}

long bin_search(const char idx[], bool (*f)(const char idx[], const char b[]), int cnt) {
  int len = cnt;
  int l = 0, r = len - 1;
  long ans = sizeof(int);
  while (l <= r) {
    int mid = l + (r - l) / 2;
    idx_loc cur;
    long pos = sizeof(int) + mid * sizeof(idx_loc);
    read_idx_file(cur, pos);
    if (f(idx, cur.idx)) {
      ans = sizeof(int) + mid * sizeof(idx_loc);
      l = mid + 1;
    }
    else {
      r = mid - 1;
    }
  }
  return ans;
}