#include "../include/memory_river.h"

#include <ctime>

template <class T>
MemoryRiver<T>::MemoryRiver(const string &file_name) {
  file.open(file_name, std::ios::in | std::ios::out | std::ios::binary);
  if (!file) {
    file.clear();
    std::ofstream tmp(file_name, std::ios::binary);
    tmp.close();
    file.open(file_name, std::ios::in | std::ios::out | std::ios::binary);
  }
}
template <class T>
MemoryRiver<T>::~MemoryRiver() {
  if (file.is_open()) {
    file.close();
  }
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
  file.clear();
  file.seekp(0);
  file.write(reinterpret_cast<char *>(&n), sizeof(int));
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
  n -= 1;
  file.clear();
  file.seekp(0);
  file.write(reinterpret_cast<char *>(&n), sizeof(int));
}