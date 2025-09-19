#include <iostream>

#include "circvector.h"
#include "linkedlist.h"

int main() {
  // Experimentation space!
  LinkedList<int> ll = LinkedList<int>();
  for(int i = 4; i >= 0; i--){
    ll.push_front(i);
  }
  for(int i = 5; i < 10; i++){
    ll.push_back(i);
  }
  ll.pop_back();
  //ll.pop_front();
  //cout << "hello" << endl;
  ll.clear();
  
}
