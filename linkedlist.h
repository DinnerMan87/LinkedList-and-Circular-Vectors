#pragma once

#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

using namespace std;

template <typename T>
class LinkedList {
 private:
  class Node {
   public:
    T data;
    Node *next;

    Node(T data) {
      this->data = data;
      this->next = nullptr;
    }

    Node(T data, Node *next) {
      this->data = data;
      this->next = next;
    }
  };

  size_t list_size;
  Node *list_front;

 public:
  /**
   * Default constructor. Creates an empty `LinkedList`.
   */
  LinkedList() {
    this->list_size = 0;
    this->list_front = nullptr;
  }

  /**
   * Returns whether the `LinkedList` is empty (i.e. whether its
   * size is 0).
   */
  bool empty() const {
    return (this->list_size==0);
  }

  /**
   * Returns the number of elements in the `LinkedList`.
   */
  size_t size() const {
    return this->list_size;
  }

  /**
   * Adds the given `T` to the front of the `LinkedList`.
   */
  void push_front(T data) {
    Node* newNode = new Node(data,this->list_front);
    this->list_front = newNode;
    this->list_size++;
  }

  /**
   * Adds the given `T` to the back of the `LinkedList`.
   */
  void push_back(T data) {
    Node* current = this->list_front;
    Node* newNode = new Node(data);
    if(this->list_size == 0){
      this->list_front = newNode;
    } else {
      if(current->next != nullptr){ 
        while(current->next != nullptr){
          current = current->next;
        }
      }
      current->next = newNode;
    }
    this->list_size++;
  }

  /**
   * Removes the element at the front of the `LinkedList`.
   *
   * If the `LinkedList` is empty, throws a `runtime_error`.
   */
  T pop_front() {
    if(this->list_size > 1){
      this->list_size--;
      Node* ptr = this->list_front;
      T toBeReturned = this->list_front->data;
      this->list_front = this->list_front->next;
      delete ptr;
      return toBeReturned;
    } else if(this->list_size == 1){
      T toBeReturned = this->list_front->data;
      delete this->list_front;
      this->list_front = nullptr;
      this->list_size--;
      return toBeReturned;
    } else {
      throw runtime_error("List is empty, Lil Bro");
    }
  }

  /**
   * Removes the element at the back of the `LinkedList`.
   *
   * If the `LinkedList` is empty, throws a `runtime_error`.
   */
  T pop_back() {
    if(this->list_size == 0){
      throw runtime_error("List is empty, Lil Bro");
    } else {
      this->list_size--;
      Node* current = this->list_front;
      Node* secondToLast = nullptr;
      if(current->next != nullptr){
        while(current->next != nullptr){
          secondToLast = current;
          current = current->next;
        }
        secondToLast->next = nullptr;
        T toBeReturned = current->data;
        delete current;
        current = nullptr;
        secondToLast = nullptr;
        return toBeReturned;
      } else {
        T toBeReturned = current->data;
        delete current;
        current = nullptr;
        this->list_front = nullptr;
        return toBeReturned;
      }
    }
  }

  /**
   * Empties the `LinkedList`, releasing all allocated memory, and resetting
   * member variables appropriately.
   */
  void clear() {
    Node* curr = this->list_front;
    Node* nextNode = nullptr;
    while(curr != nullptr){
      if(curr->next==nullptr){
        delete curr;
        curr = nullptr;
      } else {
        nextNode = curr->next;
        delete curr;
        curr = nextNode;
      }
    }
    nextNode = nullptr;
    this->list_front = nullptr;
    this->list_size = 0; 
  }

  /**
   * Destructor. Clears all allocated memory.
   */
  ~LinkedList() {
    clear();
  }

  /**
   * Returns the element at the given index in the `LinkedList`.
   *
   * If the index is invalid, throws `out_of_range`.
   */
  T &at(size_t index) const {
    if(index >= this->list_size || index < 0){
      throw out_of_range("ts out a range, cuh");
    } else {
      Node* current = this->list_front;
      for(int i = 0; i < index; i++){
        current = current->next;
      }
      return current->data;
    }
  }

  /**
   * Copy constructor. Creates a deep copy of the given `LinkedList`.
   *
   * Must run in O(N) time.
   */
  LinkedList(const LinkedList &other) { 
    this->list_size=other.list_size;
    Node* currOther = other.list_front;
    Node* currThis = this->list_front;
    Node* ptr = nullptr;
    int i = 1;
    if(currOther != nullptr){
      while(currOther != nullptr){
        Node* newNode = new Node(currOther->data);
        if(ptr != nullptr){
          ptr->next = newNode;
        }
        if(i == 1){
          this->list_front = newNode;
        }
        if(i == this->list_size && ptr != nullptr){
          ptr->next = newNode;
        }
        currThis = newNode;
        ptr = currThis;
        currOther = currOther->next;
        currThis = currThis->next;
        i++;
      }
    }else{
      this->list_front = nullptr;
    }
  }

  /**
   * Assignment operator. Sets the current `LinkedList` to a deep copy of the
   * given `LinkedList`.
   *
   * Must run in O(N) time.
   */
  LinkedList &operator=(const LinkedList &other) {
    if(this == &other){
      return *this;
    } 
    Node* currOther = other.list_front;
    Node* currThis = this->list_front;
    Node* ptrThis = nullptr;
    Node* ptr = this->list_front;
    Node* nextNode = nullptr;
    int i = 1;
    if(currOther != nullptr){
      /*while(currOther != nullptr){
        Node* newNode = new Node(currOther->data);
        if(ptrThis != nullptr){
          ptrThis->next = newNode;
        } else if(i == 1){
          this->list_front = newNode;
        } else if(i == this->list_size && ptrThis != nullptr){
          ptrThis->next = newNode;
        }
        if(ptr!=nullptr){
          nextNode = ptr->next;
        }
        delete ptr;
        currThis = newNode;
        ptrThis = currThis;
        if(currOther != nullptr){
          currOther = currOther->next;
        }
        if(currThis != nullptr){
          currThis = currThis->next;
          ptr = nextNode;
        }
        i++;
      }*/
      this->clear();
      while(currOther != nullptr){
        Node* newNode = new Node(currOther->data);
        if(ptrThis != nullptr){
          ptrThis->next = newNode;
        }
         if(i == 1){
          this->list_front = newNode;
        } 
        if(i == this->list_size && ptrThis != nullptr){
          ptrThis->next = newNode;
        }
        currThis = newNode;
        ptrThis = currThis;
        if(currOther != nullptr){
          currOther = currOther->next;
        }
        if(currThis != nullptr){
          currThis = currThis->next;
        }
        i++;
      }
    } else {
      Node* curr = this->list_front;
      Node* nextNode = nullptr;
      while(curr != nullptr){
        if(curr->next==nullptr){
          delete curr;
          curr = nullptr;
        } else {
          nextNode = curr->next;
          delete curr;
          curr = nextNode;
        }
      }
      nextNode = nullptr;
      this->list_front = nullptr;
    }
    this->list_size = other.list_size;
    return *this;
  }

  /**
   * Converts the `LinkedList` to a string. Formatted like `[0, 1, 2, 3, 4]`
   * (without the backticks -- hover the function name to see). Runs in O(N)
   * time.
   */
  string to_string() const {
    stringstream ss("");
    ss << "[";
    Node* curr = this->list_front;
    while(curr != nullptr){
      if(curr->next != nullptr){
        ss << curr->data << ", ";
      } else {
        ss << curr->data;
      }
      curr=curr->next;
    }
    ss << "]";
    string toBeReturned = ss.str();
    return toBeReturned;
  }

  /**
   * Searches the `LinkedList` for the first matching element, and returns its
   * index. If no match is found, returns "-1".
   */
  size_t find(const T &data) {
    int index = 0;
    Node* curr = this->list_front;
    while(curr != nullptr){
      if(curr->data == data){
        return index;
      }
      curr = curr->next;
      index++;
    }
    return -1;
  }

  /**
   * Remove the element at the specified index in this list.
   *
   * If the index is invalid, throws `out_of_range`.
   */
  void remove_at(size_t index){
    if(index >= this->list_size || index < 0){
      throw out_of_range("ts out a range, cuh");
    } else if(index==0 && this->list_size != 0){
      Node* curr = this->list_front;
      if(curr!=nullptr){
        this->list_front = curr->next;
      } 
      delete curr;
      this->list_size--;
      curr = nullptr;
    } else {
      Node* curr = this->list_front;
      Node* prev = nullptr;
      int i = 0;
      while(curr != nullptr){
        if(prev != nullptr && i == index && curr->next != nullptr){
          prev->next = curr->next;
          delete curr;
          curr = nullptr;
        } else if(prev != nullptr && i == index && curr->next == nullptr){
          prev->next = nullptr;
          delete curr;
          curr = nullptr;
        }
         prev = curr;
         if(curr != nullptr){
          curr = curr->next;
         }
         i++;
      }
      this->list_size--;
    }
  }

  /**
   * Inserts the given `T` as a new element in the `LinkedList` after
   * the given index. If the index is invalid, throws `out_of_range`.
   */
  void insert_after(size_t index, T data) {
    Node* curr = this->list_front;
    Node* prev = nullptr;
    int i = 0;
    if(index >= this->list_size || index < 0){
      throw out_of_range("ts out a range, cuh");
    } else if(index == this->list_size-1) {
      this->push_back(data);
    } else {
      Node* newNode = new Node(data);
      while(curr != nullptr){
        if(i == index){
          prev = curr;
        } else if(i == index+1){
          prev->next = newNode;
          newNode->next = curr;
        }
        curr = curr->next;
        i++;
      }
      this->list_size++;
    }
  }

  /**
   * Remove every other element (alternating) from the
   * `LinkedList`, starting at index 1. Must run in O(N).
   *
   * For example, if a list was `[0, 1, 2, 3, 4]`, removing every other element
   * would change the list to `[0, 2, 4]`.
   */
  void remove_every_other() {
    
  }

  /**
   * Returns a pointer to the node at the front of the `LinkedList`. For
   * autograder testing purposes only.
   */
  void *front() const {
    return this->list_front;
  }
};