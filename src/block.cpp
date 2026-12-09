
#include "../include/block.h"

#include <algorithm>
#include <cstddef>
#include <cstring>
#include <iostream>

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