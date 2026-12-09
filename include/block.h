#ifndef _block_h
#define _block_h
#include <fstream>
#include <ios>
#include <iostream>
#include <string>
#include <vector>

#include "../include/basic_fun.h"
#include "../include/memory.hpp"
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

inline MemoryRiver<idx_loc> block::idx_file("idx");
inline MemoryRiver<block> block::data_file("data");
#endif