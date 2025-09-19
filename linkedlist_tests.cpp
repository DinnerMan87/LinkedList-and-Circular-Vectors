#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "linkedlist.h"

using namespace std;
using namespace testing;

TEST(LinkedListCore, BasicTests) {
  LinkedList ll = LinkedList<int>();
  int llsize = ll.size();
  EXPECT_THAT(llsize, Eq(0))
  << "text=\"" << llsize << "\"" << endl;
  bool isEmpty = ll.empty();
  EXPECT_THAT(isEmpty, Eq(true))
  << "text=\"" << isEmpty << "\"" << endl;

  for(int i = 0; i < 3; i++){ //pushback
    ll.push_back(i);
    EXPECT_THAT(ll.at(i), Eq(i))
    << "data at " << i << " is \"" << ll.at(i) << "\"" << endl;
  }
  llsize = ll.size();
  EXPECT_THAT(llsize, Eq(3))
  << "size=\"" << llsize << "\"" << endl;
  isEmpty = ll.empty();
  EXPECT_THAT(isEmpty, Eq(false))
  << "isItEmpty=\"" << isEmpty << "\"" << endl;
  bool isCorrect = true;

  for(int i = -1; i > -3; i--){ //pushfront
    ll.push_front(i);
  }
  llsize = ll.size();
  EXPECT_THAT(llsize, Eq(5))
  << "size=\"" << llsize << "\"" << endl;
  isEmpty = ll.empty();
  EXPECT_THAT(isEmpty, Eq(false))
  << "isEmpty=\"" << isEmpty << "\"" << endl;
  for(int i = -2; i < 3; i++){ //tests if all in ll is correct
    EXPECT_THAT(ll.at(i+2), Eq(i))
    << "data at " << i << " is \"" << ll.at(i+2) << "\"" << endl;
    if(ll.at(i+2)!=i){
      isCorrect = false;
    }
  }
  EXPECT_THAT(isCorrect, Eq(true))
  << "everythingCorrect=\"" << isCorrect << "\"" << endl;

  ll.pop_back(); //popback
  llsize = ll.size();
  EXPECT_THAT(llsize, Eq(4))
  << "size=\"" << llsize << "\""<< endl;
  isEmpty = ll.empty();
  EXPECT_THAT(isEmpty, Eq(false))
  << "isEmpty=\"" << isEmpty << "\"" << endl;
  for(int i = -2; i < 2; i++){ //tests if all in ll is correct
    EXPECT_THAT(ll.at(i+2), Eq(i))
    << "data at " << i << " is \"" << isCorrect << "\"" << endl;
    if(ll.at(i+2)!=i){
      isCorrect = false;
    }
  }
  EXPECT_THAT(isCorrect, Eq(true))
  << "everythingCorrect=\"" << isCorrect << "\"" << endl;

  ll.pop_front(); //popfront
  llsize = ll.size();
  EXPECT_THAT(llsize, Eq(3))
  << "size=\"" << llsize << "\"" << endl;
  isEmpty = ll.empty();
  EXPECT_THAT(isEmpty, Eq(false))
  << "isEmpty=\"" << isEmpty << "\"" << endl;
  for(int i = -1; i < 2; i++){ //tests if all in ll is correct
    EXPECT_THAT(ll.at(i+1), Eq(i))
    << "data at " << i << " is \"" << isCorrect << "\"" << endl;
    if(ll.at(i+1)!=i){
      isCorrect = false;
    }
  }
  EXPECT_THAT(isCorrect, Eq(true))
  << "everythingCorrect=\"" << isCorrect << "\"" << endl;

  ll.clear(); //clear
  llsize = ll.size();
  EXPECT_THAT(llsize, Eq(0))
  << "size=\"" << llsize << "\"" << endl;
  isEmpty = ll.empty();
  EXPECT_THAT(isEmpty, Eq(true))
  << "isEmpty=\"" << isEmpty << "\"" << endl;

  ASSERT_THROW(ll.pop_back(),runtime_error)
  << "List empty lil bro" << endl;
  ASSERT_THROW(ll.pop_front(),runtime_error)
  << "List empty lil bro" << endl;
}

TEST(LinkedListCore, AnnoyingBuggySolutions) {
  LinkedList ll = LinkedList<int>();
  ll.push_back(0);
  int llsize = ll.size();
  EXPECT_THAT(llsize, Eq(1))
  << "size=\"" << llsize << "\"" << endl;
  bool isEmpty = ll.empty();
  EXPECT_THAT(isEmpty, Eq(false))
  << "isEmpty=\"" << isEmpty << "\"" << endl;
  ASSERT_THROW(ll.at(-1), out_of_range)
  << "Out of range thrown for at with index -1" << endl;
  ASSERT_THROW(ll.at(1), out_of_range)
  << "Out of range thrown for at with index 1" << endl;

  ll.pop_back();
  llsize = ll.size();
  EXPECT_THAT(llsize, Eq(0))
  << "size=\"" << llsize << "\"" << endl;
  isEmpty = ll.empty();
  EXPECT_THAT(isEmpty, Eq(true))
  << "isEmpty=\"" << isEmpty << "\"" << endl;

  ll.push_back(0);
  llsize = ll.size();
  EXPECT_THAT(llsize, Eq(1))
  << "size=\"" << llsize << "\"" << endl;
  isEmpty = ll.empty();
  EXPECT_THAT(isEmpty, Eq(false))
  << "isEmpty=\"" << isEmpty << "\"" << endl;
  //purposefully doesn't clear to test destructor
}

TEST(LinkedListAugmented, AugmentedTests) {
  LinkedList ll1 = LinkedList<int>();
  ll1.push_back(0);
  ll1.push_back(1);
  ll1.push_back(2);
  LinkedList ll2 = ll1;
  for(int i = 0; i < 3; i++){ 
    EXPECT_THAT(ll2.at(i), Eq(i))
    << "data at " << i << " is \"" << ll2.at(i) << "\"" << endl;
  }
  ll2.clear();
  int llsize = ll1.size();
  EXPECT_THAT(llsize, Eq(3))
  << "size=\"" << llsize << "\"" << endl;
  int isEmpty = ll1.empty();
  EXPECT_THAT(isEmpty, Eq(false))
  << "isEmpty=\"" << isEmpty << "\"" << endl;
  llsize = ll2.size();
  EXPECT_THAT(llsize, Eq(0))
  << "size=\"" << llsize << "\"" << endl;
  isEmpty = ll2.empty();
  EXPECT_THAT(isEmpty, Eq(true))
  << "isEmpty=\"" << isEmpty << "\"" << endl;

  LinkedList<int> ll3 = ll2;
  llsize = ll3.size();
  EXPECT_THAT(llsize, Eq(0))
  << "size=\"" << llsize << "\"" << endl;
  isEmpty = ll3.empty();
  EXPECT_THAT(isEmpty, Eq(true))
  << "isEmpty=\"" << isEmpty << "\"" << endl;

  ll3.push_back(1);
  ll3.push_back(2);
  ll3.push_back(3);
  ll3 = ll2;
  llsize = ll3.size();
  EXPECT_THAT(llsize, Eq(0))
  << "size=\"" << llsize << "\"" << endl;
  isEmpty = ll3.empty();
  EXPECT_THAT(isEmpty, Eq(true))
  << "isEmpty=\"" << isEmpty << "\"" << endl;

  ll2 = ll1;
  for(int i = 0; i < 3; i++){ 
    EXPECT_THAT(ll2.at(i), Eq(i))
    << "data at " << i << " is \"" << ll2.at(i) << "\"" << endl;
  }
  isEmpty = ll2.empty();
  EXPECT_THAT(isEmpty, Eq(false))
  << "isEmpty=\"" << isEmpty << "\"" << endl;

  LinkedList<int>& ll1ref = ll1;
  ll1 = ll1ref;
  for(int i = 0; i < 3; i++){ 
    EXPECT_THAT(ll1.at(i), Eq(i))
    << "data at " << i << " is \"" << ll1.at(i) << "\"" << endl;
  }
  llsize = ll1.size();
  EXPECT_THAT(llsize, Eq(3))
  << "size=\"" << llsize << "\"" << endl;
  isEmpty = ll1.empty();
  EXPECT_THAT(isEmpty, Eq(false))
  << "isEmpty=\"" << isEmpty << "\"" << endl;
  
  EXPECT_THAT(ll1.to_string(), StrEq("[0, 1, 2]"))
  << "stringified= \"" << ll1.to_string() << "\"" << endl;
  
  for(int i = 0; i < 3; i++){
    EXPECT_THAT(ll1.find(i), Eq(i))
    << "find= \"" << ll1.find(i) << endl;
  }
  EXPECT_THAT(ll1.find(3), Eq(-1))
  << "find= \"" << ll1.find(3) << endl;

  ll2.remove_at(1);
  EXPECT_THAT(ll2.at(0), Eq(0))
  << "data at " << 0 << " is \"" << ll2.at(0) << "\"" << endl;
  EXPECT_THAT(ll2.at(1), Eq(2))
  << "data at " << 1 << " is \"" << ll2.at(1) << "\"" << endl;
  ASSERT_THROW(ll2.remove_at(2), out_of_range)
  << "Out of range lil bro" << endl;


  ll1.remove_at(2);
  EXPECT_THAT(ll1.at(0), Eq(0))
  << "data at " << 0 << " is \"" << ll1.at(0) << "\"" << endl;
  EXPECT_THAT(ll1.at(1), Eq(1))
  << "data at " << 1 << " is \"" << ll1.at(1) << "\"" << endl;
  ASSERT_THROW(ll1.remove_at(2), out_of_range)
  << "Out of range lil bro" << endl;
}

TEST(LinkedListExtras, ExtraTests) {
  LinkedList<int> ll = LinkedList<int>();
  ASSERT_THROW(ll.insert_after(6,1), out_of_range)
  << "Out of range lil bro" << endl;
  ASSERT_THROW(ll.insert_after(-1,1), out_of_range)
  << "Out of range lil bro" << endl;

  for(int i = 0; i < 5; i++){
    ll.push_back(i);
  } //[0,1,2,3,4]
  ll.insert_after(4,5); //[0,1,2,3,4,5]
  EXPECT_THAT(ll.at(5), Eq(5))
  << "data at " << 5 << " is \"" << ll.at(5) << "\"" << endl;
  ASSERT_THROW(ll.insert_after(7,1), out_of_range)
  << "Out of range lil bro" << endl;
  ASSERT_THROW(ll.insert_after(-1,1), out_of_range)
  << "Out of range lil bro" << endl;
  EXPECT_THAT(ll.size(), Eq(6))
  << "size=\"" << ll.size() << "\"" << endl;

  ll.insert_after(0,100); //[0,100,1,2,3,4,5]
  EXPECT_THAT(ll.at(1), Eq(100))
  << "data at " << 1 << " is \"" << ll.at(1) << "\"" << endl;
  EXPECT_THAT(ll.size(), Eq(7))
  << "size=\"" << ll.size() << "\"" << endl;
  
  ll.remove_every_other(); //[0,1,3,5]
  EXPECT_THAT(ll.at(0), Eq(0))
  << "data at " << 0 << " is \"" << ll.at(0) << "\"" << endl;
  EXPECT_THAT(ll.at(1), Eq(1))
  << "data at " << 1 << " is \"" << ll.at(1) << "\"" << endl;
  EXPECT_THAT(ll.at(2), Eq(3))
  << "data at " << 2 << " is \"" << ll.at(2) << "\"" << endl;
  EXPECT_THAT(ll.at(3), Eq(5))
  << "data at " << 3 << " is \"" << ll.at(3) << "\"" << endl;
  EXPECT_THAT(ll.size(), Eq(4))
  << "size=\"" << ll.size() << "\"" << endl;

  ll.clear();
  /*ASSERT_THROW(ll.remove_every_other(),runtime_error)
  << "list is empty cuh" << endl;*/

  for(int i = 0; i < 4; i++){
    ll.push_back(i);
  } //[0,1,2,3]
  ll.remove_every_other(); //[0,2]
  EXPECT_THAT(ll.at(0), Eq(0))
  << "data at " << 0 << " is \"" << ll.at(0) << "\"" << endl;
  EXPECT_THAT(ll.at(1), Eq(2))
  << "data at " << 1 << " is \"" << ll.at(1) << "\"" << endl;
  EXPECT_THAT(ll.size(), Eq(2))
  << "size=\"" << ll.size() << "\"" << endl;
}