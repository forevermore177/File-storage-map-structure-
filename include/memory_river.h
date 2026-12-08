#ifndef BPT_MEMORYRIVER_HPP
#define BPT_MEMORYRIVER_HPP

#include <fstream>
#include <ios>
#include <vector>

using std::fstream;
using std::ifstream;
using std::ofstream;
using std::string;

template <class T>
class MemoryRiver {
private:
  fstream file;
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

#endif  // BPT_MEMORYRIVER_HPP
