#include "dyn_arr.h"

#include <cstdlib>
#include <exception>
#include <iostream>
#include <stdexcept>

DynamicArray::DynamicArray()
{
  this->capacity = 8;
  this->data = new float[this->capacity];
}

DynamicArray::DynamicArray(std::int64_t capacity)
{
  // check if user is dumb
  if (capacity < 1)
  {
    throw std::invalid_argument("Capacity < 1"); // https://en.cppreference.com/w/cpp/error/exception.html
    // std::exception like an animal
    // std::invalid_argument like a dog (heir of animal)
  }
  this->capacity = capacity;
  this->data = new float[this->capacity];
}

DynamicArray::DynamicArray(DynamicArray &other)
{
  this->size = other.size;
  this->capacity = other.capacity;
  this->data = new float[this->capacity]; // (*this).data

  for (int i = 0; i <= size; ++i)
  {
    this->data[i] = other.data[i];
  }
}

DynamicArray::~DynamicArray()
{
  // deallocate if allocated
  if (this->data)
  {
    delete[] this->data;
  }
}

void DynamicArray::push_back(float x)
{
  // reallocate memory
  // increase capacity
  // copy data
  // dealloc old
  // assign new to old
  if (size + 1 >= capacity)
  {
    increase_capacity(capacity * 2);
  }
  data[++size] = x;
  // data[size + 1] = x;
  // ++size;
}

float DynamicArray::add(std::int64_t idx1, std::int64_t idx2)
{
  if (idx1 > size || idx2 > size || idx1 < 0 || idx2 < 0)
  {
    throw std::invalid_argument("idx1 or idx2 out of range");
  }
  return data[idx1] + data[idx2];
}

float DynamicArray::max()
{
  if (isEmpty())
  {
    throw std::invalid_argument("Empty array");
  }
  float currentMax = -1e+38; // -1 * 10^38
  // float currentMax = std::numeric_limits<float>::lowest();
  for (int i = 0; i <= size; ++i)
  {
    if (data[i] >= currentMax)
    {
      currentMax = data[i];
    }
  }
  return currentMax;
}

float DynamicArray::min()
{
  if (isEmpty())
  {
    throw std::invalid_argument("Empty array");
  }
  float currentMin = 1e+38; // -1 * 10^38
  // float currentMin = std::numeric_limits<float>::max();
  for (int i = 0; i <= size; ++i)
  {
    if (data[i] <= currentMin)
    {
      currentMin = data[i];
    }
  }
  return currentMin;
}

void DynamicArray::clear()
{
  if (this->data)
  {
    delete[] this->data;
    this->data = nullptr;
  }
  size = -1;
  capacity = 8;
}

void DynamicArray::reinitialize()
{
  clear();
  data = new float[capacity](); // init with zeros
}

void DynamicArray::printData()
{
  if (isEmpty())
  {
    return;
  }
  for (int i = 0; i <= size; ++i)
  {
    std::cout << data[i] << " ";
  }
  std::cout << std::endl;
}

float DynamicArray::operator[](std::int64_t idx)
{
  if (isEmpty() || idx < 0 || idx > size)
  {
    throw std::invalid_argument("Out of range");
  }
  return data[size - idx]; // Arabic operator[]
  // return data[idx];     // European operator[]
}

float DynamicArray::operator()()
{
  if (isEmpty())
  {
    return 0;
  }
  float sum = 0;
  for (int i = 0; i <= size; ++i)
  {
    sum += data[i];
  }
  return sum;
}

void DynamicArray::push_front(float val)
{
  if (size + 1 >= capacity)
  {
    std::int64_t newCapacity = capacity * 2;
    float *tempArray = new float[newCapacity];
    for (int i = 0; i < capacity; ++i)
    {
      tempArray[i + 1] = data[i];
    }
    delete[] data;
    data = tempArray;
    capacity = newCapacity;
  }
  else
  {
    data[++size] = 0;
    for (int i = size; i > 0; --i)
    {
      data[i] = data[i - 1];
    }
  }
  data[0] = val;
}

float DynamicArray::front()
{
  if (isEmpty())
  {
    throw std::invalid_argument("Empty array");
  }
  return data[0];
}

float DynamicArray::back()
{
  if (isEmpty())
  {
    throw std::invalid_argument("Empty array");
  }
  return data[size];
}

void DynamicArray::insert(std::int64_t idx, float val)
{
  if (isEmpty() || idx < 0 || idx > size)
  {
    throw std::invalid_argument("Out of range");
  }
  if (size + 1 >= capacity)
  {
    std::int64_t newCapacity = capacity * 2;
    float *tempArray = new float[newCapacity];
    for (int i = 0; i < idx; ++i)
    {
      tempArray[i] = data[i];
    }
    for (int i = idx; i < capacity; ++i)
    {
      tempArray[i + 1] = data[i];
    }
    delete[] data;
    data = tempArray;
    capacity = newCapacity;
  }
  else
  {
    data[++size] = 0;
    for (int i = size; i > idx; --i)
    {
      data[i] = data[i - 1];
    }
  }
  data[idx] = val;
}

void DynamicArray::remove(std::int64_t idx)
{
  if (isEmpty() || idx < 0 || idx > size)
  {
    throw std::invalid_argument("Out of range");
  }
  for (int i = idx; i < size; ++i)
  {
    data[i] = data[i + 1];
  }
  --size;
}

void DynamicArray::erase_after(std::int64_t idx)
{
  if (isEmpty() || idx < 0 || idx > size)
  {
    throw std::invalid_argument("Out of range");
  }
  size = size - idx;
}

void DynamicArray::increase_capacity(std::int64_t newCapacity)
{
  if (newCapacity <= capacity)
    return;

  float *tempArray = new float[newCapacity];
  for (int i = 0; i < capacity; ++i)
  {
    tempArray[i] = data[i];
  }
  delete[] data;
  data = tempArray;
  capacity = newCapacity;
}

void DynamicArray::decrease_capacity(std::int64_t newCapacity)
{
  if (newCapacity <= 0)
  {
    throw std::invalid_argument("Capacity out of range");
  }

  if (newCapacity > capacity)
  {
    throw std::invalid_argument("Use increase_capacity");
  }
  if (newCapacity <= size)
    size = newCapacity - 1;
  float *tempArray = new float[newCapacity];
  for (int i = 0; i <= size; ++i)
  {
    tempArray[i] = data[i];
  }
  delete[] data;
  data = tempArray;
  capacity = newCapacity;
}
