#include "dyn_arr.h"
#include <iostream>

int main()
{
  DynamicArray arr;
  arr.push_back(3);
  arr.push_back(4);
  arr.push_back(5);
  arr.printData();
  std::cout << arr.min() << arr.size << std::endl;
  std::cout << arr.max() << std::endl;
  std::cout << arr.add(0, 2) << std::endl;
  // arr.clear();
  arr.printData();
  std::cout << arr[2] << std::endl;
  // std::cout << arr.operator[](2) << std::endl;
  // std::cout << arr() << std::endl;
  std::cout << arr.operator()() << std::endl;

  std::cout << std::endl;
  arr.printData();
  arr.push_front(-1);
  arr.push_front(-2);
  arr.printData();
  std::cout << "Front: " << arr.front() << " | Back: " << arr.back() << std::endl;
  arr.insert(0, -2.5);
  arr.insert(5, 4.5);
  arr.printData();
  arr.remove(5);
  arr.remove(0);
  arr.printData();
  arr.erase_after(2);
  arr.printData();
  arr.decrease_capacity(1);
  arr.printData();
  return 0;
}
