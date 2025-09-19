#pragma once

#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

using namespace std;

template <typename T>
class CircVector {
 private:
  T *data;
  size_t vec_size;
  size_t capacity;
  size_t front_idx;

  // TODO_STUDENT: add private helper functions, such as resize
  // You may also find a "wrapping" function helpful.

  void resize(){
    this->capacity *= 2;
    T* newData = new T[this->capacity];
    for(size_t i = 0; i < this->vec_size; i++){
      newData[i]=this->data[(i+this->front_idx)%(this->capacity/2)];
    }
    delete[] data;
    data = newData;
    front_idx = 0;
  }
 public:
  /**
   * Default constructor. Creates an empty `CircVector` with capacity 10.
   */
  CircVector() {
    this->vec_size = 0;
    this->capacity = 10;
    this->front_idx = 0;
    this->data = new T[this->capacity];
  }

  /**
   * Creates an empty `CircVector` with given capacity. Capacity must exceed 0.
   */
  CircVector(size_t capacity) {
    this->vec_size = 0;
    this->capacity = capacity;
    this->front_idx = 0;
    this->data = new T[this->capacity];
  }

  /**
   * Returns whether the `CircVector` is empty (i.e. whether its
   * size is 0).
   */
  bool empty() const {
    return (vec_size==0);
  }

  /**
   * Returns the number of elements in the `CircVector`.
   */
  size_t size() const {
    return vec_size;
  }

  /**
   * Adds the given `T` to the front of the `CircVector`.
   */
  void push_front(T elem) {
    if(this->vec_size == this->capacity){
      this->resize();
      this->front_idx = this->capacity-1;
      this->data[front_idx] = elem;
    } else {
      if(this->front_idx == 0 && this->vec_size != 0){
        this->front_idx = this->capacity-1;
        this->data[this->front_idx] = elem;
      } else if(this->front_idx == 0 && this->vec_size == 0) {
        this->data[0] = elem;
      } else {
        this->front_idx--;
        this->data[this->front_idx] = elem;
      }
    }
    this->vec_size++;
  }

  /**
   * Adds the given `T` to the back of the `CircVector`.
   */
  void push_back(T elem) {
    if(this->vec_size == this->capacity){
      this->resize();
      this->data[(this->vec_size+this->front_idx)%this->capacity] = elem;
    } else { 
      this->data[(this->vec_size+this->front_idx)%this->capacity] = elem;
    }
    this->vec_size++;
  }

  /**
   * Removes the element at the front of the `CircVector`.
   *
   * If the `CircVector` is empty, throws a `runtime_error`.
   */
  T pop_front() {
    if(vec_size == 0){
      throw runtime_error("vector is empty lil bro");
    }
    T deletedItem = this->data[front_idx];
    //delete this->data[front_idx];
    if(this->front_idx == this->capacity-1){
      this->front_idx = 0;
    } else {
      this->front_idx++;
    }
    this->vec_size--;
    return deletedItem;
  }

  /**
   * Removes the element at the back of the `CircVector`.
   *
   * If the `CircVector` is empty, throws a `runtime_error`.
   */
  T pop_back() {
    if(this->vec_size == 0){
      throw runtime_error("vector is empty lil bro");
    }
    T deletedItem = this->at(vec_size-1);
    //delete this->data[this->vec_size-1];
    this->vec_size--;
    return deletedItem;
  }

  /**
   * Removes all elements from the `CircVector`.
   */
  void clear() {
    this->vec_size = 0;
    this->front_idx = 0;
  }

  /**
   * Destructor. Clears all allocated memory.
   */
  ~CircVector() {
    delete[] this->data;
  }

  /**
   * Returns the element at the given index in the `CircVector`.
   *
   * If the index is invalid, throws `out_of_range`.
   */
  T &at(size_t index) const {
    if(index >= this->capacity || index < 0 || index >= this->vec_size){
      throw out_of_range("out of range");
    }
    return this->data[(index+this->front_idx)%this->capacity];
  }

  /**
   * Copy constructor. Creates a deep copy of the given `CircVector`.
   *
   * Must run in O(N) time.
   */
  CircVector(const CircVector &other) {
    this->vec_size=other.vec_size;
    this->front_idx=other.front_idx;
    this->capacity=other.capacity;
    this->data=new T[this->capacity];
    for(int i = 0; i < this->vec_size; i++){
      data[i]=other.at(i);
    }
  }

  /**
   * Assignment operator. Sets the current `CircVector` to a deep copy of the
   * given `CircVector`.
   *
   * Must run in O(N) time.
   */
  CircVector &operator=(const CircVector &other) {
    if(this == &other){
      return *this;
    }
    this->vec_size=other.vec_size;
    this->front_idx=other.front_idx;
    this->capacity=other.capacity;
    delete[] data;
    this->data = new T[this->capacity];
    for(int i = 0; i < this->vec_size; i++){
      data[i]=other.at(i);
    }
    return *this;
  }

  /**
   * Converts the `CircVector` to a string. Formatted like `[0, 1, 2, 3, 4]`
   * (without the backticks -- hover the function name to see). Runs in O(N)
   * time.
   */
  string to_string() const {
    stringstream ss("");
    ss << "[";
    for(int i = 0; i < this->vec_size; i++){
      if(i < this->vec_size-1){
        ss << this->at(i) << ", ";
      } else {
        ss << this->at(i);
      }
    }
    ss << "]";
    string toBeReturned = ss.str();
    return toBeReturned;
  }

  /**
   * Searches the `CircVector` for the first matching element, and returns its
   * index in the `CircVector`. If no match is found, returns "-1".
   */
  size_t find(const T &target) {
    for(int i = 0; i < this->vec_size; i++){
      if(this->at(i)==target){
        return i;
      }
    }
    return -1;
  }

  /**
   * Remove the element at the specified index in this list.
   *
   * If the index is invalid, throws `out_of_range`.
   */
  void remove_at(size_t index) {
    if(index >= this->vec_size || index < 0){
      throw out_of_range("ts out a range, cuh");
    }
    T before;
    T after;
    if(this->vec_size == 1){
      this->front_idx=0;
      this->vec_size--;
    } else if(index == this->vec_size-1) {
      this->vec_size--;
    } else {
      for(int i = 0; i < this->vec_size-1; i++){
        after = this->at(i+1);
        if(i >= index){
          data[(i+this->front_idx)%this->capacity] = after;
        }
      }
      this->vec_size--;
    }
  }

  /**
   * Inserts the given `T` as a new element in the `CircVector` after
   * the given index. If the index is invalid, throws `out_of_range`.
   */
  void insert_after(size_t index, T elem) {
  }

  /**
   * Remove every other element (alternating) from the
   * `CircVector`, starting at index 1. Must run in O(N). May not reallocate.
   *
   * For example, if a list was `[0, 1, 2, 3, 4]`, removing every other element
   * would change the list to `[0, 2, 4]`.
   */
  void remove_every_other() {
  }

  /**
   * Returns a pointer to the underlying memory managed by the `CircVec`.
   * For autograder testing purposes only.
   */
  T *get_data() const {
    return this->data;
  }

  /**
   * Returns the capacity of the underlying memory managed by the `CircVec`. For
   * autograder testing purposes only.
   */
  size_t get_capacity() const {
    return this->capacity;
  }
};