// 主文件: src/tokens.cpp
// ============================================================

// ===== 源文件: src/basic_fun.cpp =====

// ----- 头文件: include/basic_fun.h -----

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
// ----- 头文件结束: include/basic_fun.h -----

#include <cstring>

// ----- 头文件: include/block.h -----
#include <ios>
#include <string>
#include <vector>

// ----- 头文件: include/memory.hpp -----

using std::fstream;
using std::ifstream;
using std::ofstream;
using std::string;

template <class T>
class MemoryRiver {
private:
  fstream file;
  string file_name;
  int sizeofT = sizeof(T);

public:
  MemoryRiver() = default;
  MemoryRiver(const string &file_name);
  ~MemoryRiver();

  // 在文件末尾写入类对象t，并返回写入的位置索引index
  long write(T &t);
  // 返回可写入的合适位置
  long write_pos();
  // 写入文件开头数据结构的总数
  void write_cnt_(int &num);
  // 用t的值更新位置索引index对应的对象
  void update(T &t, const long &index);
  // 读出位置索引index对应的T对象的值并赋值给t
  void read(T &t, const long &index);
  // 读出文件开头数据结构的总数
  void read_cnt_(int &num);
  // 数组式移动，index 是绝对偏移位置
  void Insert(const long &index, const T &t);
  void Delete(const long &index);
};

template <class T>
MemoryRiver<T>::MemoryRiver(const string &file_name) {
  this->file_name = file_name;
  file.open(file_name, std::ios::in | std::ios::out | std::ios::binary);
  if (!file) {
    std::ofstream tmp(file_name, std::ios::binary);
    tmp.close();
    file.open(file_name, std::ios::in | std::ios::out | std::ios::binary);
  }
}

template <class T>
MemoryRiver<T>::~MemoryRiver() {
  file.flush();
  file.close();
}

template <class T>
long MemoryRiver<T>::write(T &t) {
  file.clear();
  file.seekp(0, std::ios::end);
  long idx = file.tellp();
  file.write(reinterpret_cast<char *>(&t), sizeofT);
  return idx;
}

template <class T>
long MemoryRiver<T>::write_pos() {
  file.clear();
  file.seekp(0, std::ios::end);
  return file.tellp();
}

template <class T>
void MemoryRiver<T>::write_cnt_(int &num) {
  file.clear();
  file.seekp(0);
  file.write(reinterpret_cast<char *>(&num), sizeof(int));
}
template <class T>
void MemoryRiver<T>::update(T &t, const long &index) {
  file.clear();
  file.seekp(index);
  file.write(reinterpret_cast<char *>(&t), sizeofT);
}
template <class T>
void MemoryRiver<T>::read(T &t, const long &index) {
  file.clear();
  file.seekg(index);
  file.read(reinterpret_cast<char *>(&t), sizeofT);
}
template <class T>
void MemoryRiver<T>::read_cnt_(int &num) {
  num = 0;
  file.clear();
  file.seekg(0);
  file.read(reinterpret_cast<char *>(&num), sizeof(int));
}

template <class T>
void MemoryRiver<T>::Insert(const long &index, const T &t) {
  file.clear();
  int n = 0;
  file.seekg(0);
  file.read(reinterpret_cast<char *>(&n), sizeof(int));
  if (!file) {
    n = 0;
    file.clear();
  }
  long length = sizeof(int) + (long)n * sizeofT - index;
  std::vector<char> buffer(length);
  if (length > 0) {
    file.clear();
    file.seekg(index);
    file.read(buffer.data(), length);
    file.clear();
    file.seekp(index + sizeofT);
    file.write(buffer.data(), length);
  }
  file.clear();
  file.seekp(index);
  file.write(reinterpret_cast<const char *>(&t), sizeofT);

  n += 1;
  file.seekp(0);
  file.write(reinterpret_cast<char *>(&n), sizeof(int));
  file.clear();
}
template <class T>
void MemoryRiver<T>::Delete(const long &index) {
  file.clear();
  int n = 0;
  file.seekg(0);
  file.read(reinterpret_cast<char *>(&n), sizeof(int));
  if (!file) {
    n = 0;
    file.clear();
  }
  long length = sizeof(int) + (long)(n - 1) * sizeofT - index;
  std::vector<char> buffer(length);
  if (length > 0) {
    file.clear();
    file.seekg(index + sizeofT);
    file.read(buffer.data(), length);
    file.clear();
    file.seekp(index);
    file.write(buffer.data(), length);
  }
  file.clear();
  n -= 1;
  file.seekp(0);
  file.write(reinterpret_cast<char *>(&n), sizeof(int));
}

// ----- 头文件结束: include/memory.hpp -----

class k_v {  // 69
public:
  char index[Slen];
  int value;
  k_v() {
    for (int i = 0; i < Slen; i++) {
      index[i] = '\0';
    }
  }
  k_v(const char s[], int v) : value(v) {
    int i = 0;
    for (; s[i] != '\0'; i++) {
      index[i] = s[i];
    }
    for (; i < Slen; i++) {
      index[i] = '\0';
    }
  }

  friend bool operator>(const k_v &a, const k_v &b);
  friend bool operator==(const k_v &a, const k_v &b);
};
bool operator>(const k_v &a, const k_v &b);
bool operator==(const k_v &a, const k_v &b);

constexpr int maxvolume = 227;

class litter {
private:
  int volume = 0;
  k_v data[maxvolume];
};

class block {  // 4096*4=16384
private:
  int volume = 0;
  k_v data[maxvolume];
  char litterc[16384 - sizeof(litter)] = {};
  static MemoryRiver<idx_loc> idx_file;
  static MemoryRiver<block> data_file;

public:
  block() = default;
  block(k_v d[]) {
    for (int i = 0; i < maxvolume; i++) {
      data[i] = d[i];
    }
  }
  // 插入一条数据，考虑初始为空的情况
  block(k_v single_data);

  // 二分查找当前数据在data中最终合适的插入位置
  // 确保块未满
  void insert(k_v single_data);

  bool isfull() {
    return volume == maxvolume;
  }

  friend void init_(k_v single_data);
  friend void insert_mid(const long &pos, k_v single_data);
  friend void find_read(const long &beg, const long &end, const char newindex[]);
  friend void delete_all(const long &beg, const long &end, k_v single_data);
  friend void split_block(const long &pos, const long &block_loc, k_v single_data, block &oldblock);
  friend void block_insert_front(const long &pos, const long &stloc, k_v single_data,
                                 block &oldblock);
  friend void block_insert_mid(const long &st_loc, k_v single_data, block &oldblock);
  friend int read_cnt();
  friend void read_idx_file(idx_loc &ans, const long &pos);
};
void init_(k_v single_data);
void insert_mid(const long &pos, k_v single_data);
void find_read(const long &beg, const long &end, const char newindex[]);
void delete_all(const long &beg, const long &end, k_v single_data);
void split_block(const long &pos, const long &block_loc, k_v single_data, block &oldblock);
void block_insert_front(const long &pos, const long &stloc, k_v single_data, block &oldblock);
void block_insert_mid(const long &st_loc, k_v single_data, block &oldblock);
int read_cnt();
void read_idx_file(idx_loc &ans, const long &pos);

MemoryRiver<idx_loc> block::idx_file("idx");
MemoryRiver<block> block::data_file("data");
// ----- 头文件结束: include/block.h -----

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
// ===== 源文件结束: src/basic_fun.cpp =====

// ===== 源文件: src/block.cpp =====

#include <algorithm>
#include <cstddef>

bool operator>(const k_v &a, const k_v &b) {
  int res = strcmp(a.index, b.index);
  if (res == 0) {
    return a.value > b.value;
  }
  else {
    return res > 0;
  }
}
bool operator==(const k_v &a, const k_v &b) {
  if (strcmp(a.index, b.index) == 0) {
    return a.value == b.value;
  }
  else {
    return false;
  }
}
block::block(k_v single_data) {
  data[0] = single_data;
  volume++;
}
void block::insert(k_v single_data) {
  if (volume == 0) {
    data[0] = single_data;
  }
  else {
    int l, r, ans;
    l = ans = 0;
    r = volume - 1;
    while (l <= r) {
      int mid = l + (r - l) / 2;
      if (single_data > data[mid]) {
        ans = mid + 1;
        l = mid + 1;
      }
      else {
        r = mid - 1;
      }
    }
    for (int j = volume; j > ans; j--) {
      data[j] = data[j - 1];
    }
    data[ans] = single_data;
  }
  volume++;
}

void init_(k_v single_data) {
  block firstblock(single_data);
  int num = 1;
  block::idx_file.write_cnt_(num);
  long write_loc = block::data_file.write(firstblock);
  idx_loc firstidx(single_data.index, write_loc);
  block::idx_file.update(firstidx, sizeof(int));  // 固定写 count 之后的第一格
}

void insert_mid(const long &pos, k_v single_data) {
  idx_loc target;
  block::idx_file.read(target, pos);
  block curblock;
  block::data_file.read(curblock, target.location);
  if (strcmp(target.idx, single_data.index) > 0) {
    if (curblock.isfull()) {
      split_block(pos, target.location, single_data, curblock);
    }
    else {
      block_insert_front(pos, target.location, single_data, curblock);
    }
  }
  else {
    if (curblock.isfull()) {
      split_block(pos, target.location, single_data, curblock);
    }
    else {
      block_insert_mid(target.location, single_data, curblock);
    }
  }
}

void block_insert_front(const long &pos, const long &stloc, k_v single_data, block &oldblock) {
  idx_loc new_idx(single_data.index, stloc);
  block::idx_file.update(new_idx, pos);
  oldblock.insert(single_data);
  block::data_file.update(oldblock, stloc);
}

void block_insert_mid(const long &st_loc, k_v single_data, block &oldblock) {
  oldblock.insert(single_data);
  block::data_file.update(oldblock, st_loc);
}

void split_block(const long &pos, const long &block_loc, k_v single_data, block &oldblock) {
  block newblock;
  oldblock.volume /= 2;
  newblock.volume = maxvolume - oldblock.volume;
  for (int i = oldblock.volume; i < maxvolume; i++) {
    newblock.data[i - oldblock.volume] = oldblock.data[i];
  }
  if (single_data > newblock.data[0]) {
    newblock.insert(single_data);
  }
  else {
    oldblock.insert(single_data);
  }
  idx_loc old_changed_idx(oldblock.data[0].index, block_loc);
  idx_loc new_changed_idx(newblock.data[0].index, block::data_file.write_pos());
  block::idx_file.update(old_changed_idx, pos);
  block::idx_file.Insert(pos + sizeof(idx_loc), new_changed_idx);
  block::data_file.update(oldblock, block_loc);
  block::data_file.write(newblock);
}

int read_cnt() {
  int n;
  block::idx_file.read_cnt_(n);
  return n;
}

void find_read(const long &beg, const long &end, const char newindex[]) {
  int cnt = read_cnt();
  if (cnt == 0) {
    std::cout << "null\n";
    return;
  }
  bool flag = false;
  // 保证了块内有序，但未保证跨块单调！
  std::vector<int> vals;
  for (long p = beg; p <= end; p += sizeof(idx_loc)) {
    idx_loc cur_i;
    block cur_b;
    block::idx_file.read(cur_i, p);
    block::data_file.read(cur_b, cur_i.location);
    for (int i = 0; i < cur_b.volume; i++) {
      if (strcmp(cur_b.data[i].index, newindex) == 0) {
        vals.push_back(cur_b.data[i].value);
        if (!flag) {
          flag = true;
        }
      }
      else if (flag) {
        break;
      }
    }
  }
  if (vals.empty()) {
    std::cout << "null\n";
    return;
  }
  std::sort(vals.begin(), vals.end());
  for (size_t i = 0; i < vals.size(); i++) {
    if (i != 0) std::cout << ' ';
    std::cout << vals[i];
  }
  std::cout << '\n';
}

void delete_all(const long &beg, const long &end, k_v single_data) {
  bool flag = false;
  bool changed_min_idx = false;
  for (long p = beg; p <= end; p += sizeof(idx_loc)) {
    idx_loc cur_i;
    block cur_b;
    block::idx_file.read(cur_i, p);
    block::data_file.read(cur_b, cur_i.location);
    for (int i = 0; i < cur_b.volume; i++) {
      if (cur_b.data[i] == single_data) {
        if (i == 0) changed_min_idx = true;
        cur_b.volume--;
        for (int j = i; j < cur_b.volume; j++) {
          cur_b.data[j] = cur_b.data[j + 1];
        }
        flag = true;
        break;
      }
    }
    if (flag) {
      if (cur_b.volume == 0) {  // 删成空块
        block::idx_file.Delete(p);
      }
      else {
        if (changed_min_idx) {
          idx_loc new_cur_i(cur_b.data[0].index, cur_i.location);
          block::idx_file.update(new_cur_i, p);
        }
        block::data_file.update(cur_b, cur_i.location);
      }
      return;
    }
  }
}

void read_idx_file(idx_loc &ans, const long &pos) {
  block::idx_file.read(ans, pos);
}
// ===== 源文件结束: src/block.cpp =====

// ===== 源文件: src/filestore.cpp =====

// ----- 头文件: include/tokens.h -----

std::vector<std::string> tokenizer();

// ----- 头文件结束: include/tokens.h -----

void insert_idx(const char index[], int value);
void delete_idx(const char index[], int value);
void find_idx(const char index[]);

int main() {
  std::cin.tie(nullptr);
  std::ios::sync_with_stdio(false);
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
  int cnt = read_cnt();
  if (cnt == 0) {
    init_({index, value});
  }
  else {
    long search_ans = bin_search(index, cmp_insert, cnt);
    insert_mid(search_ans, {index, value});
  }
}
void find_idx(const char index[]) {
  int cnt = read_cnt();
  if (cnt == 0) {
    std::cout << "null\n";
    return;
  }
  long search_beg = bin_search(index, cmp_find, cnt);
  long search_end = bin_search(index, cmp_insert, cnt);
  find_read(search_beg, search_end, index);
}
void delete_idx(const char index[], int value) {
  int cnt = read_cnt();
  if (cnt == 0) return;
  long search_beg = bin_search(index, cmp_find, cnt);
  long search_end = bin_search(index, cmp_insert, cnt);
  delete_all(search_beg, search_end, {index, value});
}
// ===== 源文件结束: src/filestore.cpp =====

// ===== 源文件: src/tokens.cpp =====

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
// ===== 源文件结束: src/tokens.cpp =====
