#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "circvector.h"

using namespace std;
using namespace testing;

TEST(CircVectorCore, BasicTests) {
  CircVector cv = CircVector<int>();
  int cvsize = cv.size();
  EXPECT_THAT(cvsize, Eq(0))
  << "size = \"" << cvsize << "\"";
  bool isEmpty = cv.empty();
  EXPECT_THAT(isEmpty, Eq(true))
  << "isEmpty = \"" << isEmpty << "\"";

  for(int i = 0; i < 3; i++){ //pushback
    cv.push_back(i);
    EXPECT_THAT(cv.at(i), Eq(i))
    << "data at " << i << " is \"" << cv.at(i) << "\"" << endl;
  } //[0,1,2, , , , , , , ]
  cvsize = cv.size();
  EXPECT_THAT(cvsize, Eq(3))
  << "size=\"" << cvsize << "\"" << endl;
  isEmpty = cv.empty();
  EXPECT_THAT(isEmpty, Eq(false))
  << "isItEmpty=\"" << isEmpty << "\"" << endl;

  for(int i = -1; i > -3; i--){ //pushfront
    cv.push_front(i);
  } // [0,1,2, , , , , ,-2,-1]
  cvsize = cv.size(); 
  EXPECT_THAT(cvsize, Eq(5))
  << "size=\"" << cvsize << "\"" << endl;
  isEmpty = cv.empty();
  EXPECT_THAT(isEmpty, Eq(false))
  << "isEmpty=\"" << isEmpty << "\"" << endl;
// 
  EXPECT_THAT(cv.at(0), Eq(-2)) 
  << "data at " << 0 << " is \"" << cv.at(0) << "\"" << endl;
  EXPECT_THAT(cv.at(1), Eq(-1))
  << "data at " << 1 << " is \"" << cv.at(1) << "\"" << endl;
  EXPECT_THAT(cv.at(2), Eq(0))
  << "data at " << 2 << " is \"" << cv.at(2) << "\"" << endl;
  EXPECT_THAT(cv.at(3), Eq(1))
  << "data at " << 3 << " is \"" << cv.at(3) << "\"" << endl;
  EXPECT_THAT(cv.at(4), Eq(2))
  << "data at " << 4 << " is \"" << cv.at(4) << "\"" << endl;

  cv.pop_back(); //popback
  cvsize = cv.size();
  EXPECT_THAT(cvsize, Eq(4))
  << "size=\"" << cvsize << "\""<< endl;
  isEmpty = cv.empty();
  EXPECT_THAT(isEmpty, Eq(false))
  << "isEmpty=\"" << isEmpty << "\"" << endl;
//
  EXPECT_THAT(cv.at(0), Eq(-2)) // [0,1, , , , , , ,-2,-1]
  << "data at " << 0 << " is \"" << cv.at(0) << "\"" << endl;
  EXPECT_THAT(cv.at(1), Eq(-1))
  << "data at " << 1 << " is \"" << cv.at(1) << "\"" << endl;
  EXPECT_THAT(cv.at(2), Eq(0))
  << "data at " << 2 << " is \"" << cv.at(2) << "\"" << endl;
  EXPECT_THAT(cv.at(3), Eq(1))
  << "data at " << 3 << " is \"" << cv.at(3) << "\"" << endl;

  cv.pop_front(); //popfront
  cvsize = cv.size();
  EXPECT_THAT(cvsize, Eq(3))
  << "size=\"" << cvsize << "\"" << endl;
  isEmpty = cv.empty();
  EXPECT_THAT(isEmpty, Eq(false))
  << "isEmpty=\"" << isEmpty << "\"" << endl;
//
  EXPECT_THAT(cv.at(0), Eq(-1)) // [0,1, , , , , , , ,-1]
  << "data at " << 0 << " is \"" << cv.at(0) << "\"" << endl;
  EXPECT_THAT(cv.at(1), Eq(0))
  << "data at " << 1 << " is \"" << cv.at(1) << "\"" << endl;
  EXPECT_THAT(cv.at(2), Eq(1))
  << "data at " << 2 << " is \"" << cv.at(2) << "\"" << endl;

  cv.push_back(2); //testing  if pushback work when wrap arround
cvsize = cv.size();
  EXPECT_THAT(cvsize, Eq(4))
  << "size=\"" << cvsize << "\"" << endl;
  isEmpty = cv.empty();
  EXPECT_THAT(isEmpty, Eq(false))
  << "isEmpty=\"" << isEmpty << "\"" << endl;
//
  EXPECT_THAT(cv.at(0), Eq(-1)) // [0,1,2, , , , , , ,-1]
  << "data at " << 0 << " is \"" << cv.at(0) << "\"" << endl;
  EXPECT_THAT(cv.at(1), Eq(0))
  << "data at " << 1 << " is \"" << cv.at(1) << "\"" << endl;
  EXPECT_THAT(cv.at(2), Eq(1))
  << "data at " << 2 << " is \"" << cv.at(2) << "\"" << endl;
  EXPECT_THAT(cv.at(3), Eq(2))
  << "data at " << 3 << " is \"" << cv.at(3) << "\"" << endl;

  cv.clear(); //clear
  cvsize = cv.size();
  EXPECT_THAT(cvsize, Eq(0))
  << "size=\"" << cvsize << "\"" << endl;
  isEmpty = cv.empty();
  EXPECT_THAT(isEmpty, Eq(true))
  << "isEmpty=\"" << isEmpty << "\"" << endl;

  ASSERT_THROW(cv.pop_back(),runtime_error)
  << "List empty lil bro" << endl;
  ASSERT_THROW(cv.pop_front(),runtime_error)
  << "List empty lil bro" << endl;
}

TEST(CircVectorCore, AnnoyingBuggySolutions) {
  CircVector cv = CircVector<int>(5);
  int cvsize = cv.size();
  EXPECT_THAT(cvsize, Eq(0))
  << "size = \"" << cvsize << "\"";
  bool isEmpty = cv.empty();
  EXPECT_THAT(isEmpty, Eq(true))
  << "isEmpty = \"" << isEmpty << "\"";

  ASSERT_THROW(cv.at(-1), out_of_range)
  << "Out of range thrown for at with index -1" << endl;
  ASSERT_THROW(cv.at(1), out_of_range)
  << "Out of range thrown for at with index 1" << endl;

  for(int i = 0; i < 5; i++){
    if(i==0){
      cv.push_front(i);
      EXPECT_THAT(cv.at(0),Eq(0))
      << "data at " << 0 << " is \"" << cv.at(0) << "\"" << endl;
    } else {
      cv.push_back(i);
      EXPECT_THAT(cv.at(i), Eq(i))
      << "data at " << i << " is \"" << cv.at(i) << "\"" << endl;
    }
  } // [0,1,2,3,4]
  cvsize=cv.size();
  EXPECT_THAT(cvsize, Eq(5))
  << "size = \"" << cvsize << "\"";
  isEmpty = cv.empty();
  EXPECT_THAT(isEmpty, Eq(false))
  << "isEmpty = \"" << isEmpty << "\"";

  cv.push_back(5); //[0,1,2,3,4,5, , , , ]
  for(int i = 0; i < 6; i++){
    EXPECT_THAT(cv.at(i), Eq(i))
      << "data at " << i << " is \"" << cv.at(i) << "\"" << endl;
  }
  cvsize=cv.size();
  EXPECT_THAT(cvsize, Eq(6))
  << "size = \"" << cvsize << "\"";
  isEmpty = cv.empty();
  EXPECT_THAT(isEmpty, Eq(false))
  << "isEmpty = \"" << isEmpty << "\"";

  for(int i = 6; i < 10; i++){
    cv.push_back(i);
  } //[0,1,2,3,4,5,6,7,8,9]
  cv.push_front(-1); //[0,1,2,3,4,5,6,7,8,9, , , , , , , , ,-1]
  for(int i = 1; i < 11; i++){
    EXPECT_THAT(cv.at(i), Eq(i-1))
    << "data at " << i << " is \"" << cv.at(i) << "\"" << endl; 
  }
  EXPECT_THAT(cv.at(0), Eq(-1))
  << "data at " << 0 << " is \"" << cv.at(0) << "\"" << endl; 
  cvsize=cv.size();
  EXPECT_THAT(cvsize, Eq(11))
  << "size = \"" << cvsize << "\"";
  isEmpty = cv.empty();
  EXPECT_THAT(isEmpty, Eq(false))
  << "isEmpty = \"" << isEmpty << "\"";
  ASSERT_THROW(cv.at(11),out_of_range)
  << "Out of range thrown for at with index 11" << endl;

  //purposefully doesn't clear to test destructor
}

TEST(CircVectorAugmented, AugmentedTests) {
  CircVector cv1 = CircVector<int>();
  cv1.push_back(0);
  cv1.push_back(1);
  cv1.push_back(2);
  CircVector cv2 = cv1;
  for(int i = 0; i < 3; i++){ 
    EXPECT_THAT(cv2.at(i), Eq(i))
    << "data at " << i << " is \"" << cv2.at(i) << "\"" << endl;
  }
  cv2.clear();
  int cvsize = cv1.size();
  EXPECT_THAT(cvsize, Eq(3))
  << "size=\"" << cvsize << "\"" << endl;
  int isEmpty = cv1.empty();
  EXPECT_THAT(isEmpty, Eq(false))
  << "isEmpty=\"" << isEmpty << "\"" << endl;
  cvsize = cv2.size();
  EXPECT_THAT(cvsize, Eq(0))
  << "size=\"" << cvsize << "\"" << endl;
  isEmpty = cv2.empty();
  EXPECT_THAT(isEmpty, Eq(true))
  << "isEmpty=\"" << isEmpty << "\"" << endl;

  cv2 = cv1;
  for(int i = 0; i < 3; i++){ 
    EXPECT_THAT(cv2.at(i), Eq(i))
    << "data at " << i << " is \"" << cv2.at(i) << "\"" << endl;
  } 
  isEmpty = cv2.empty();
  EXPECT_THAT(isEmpty, Eq(false))
  << "isEmpty=\"" << isEmpty << "\"" << endl;
 
  /*ASSERT_THROW(cv1= cv2, runtime_error)
  << "Can't set something to an empty list" << endl;
  ASSERT_THROW(CircVector cv3 = cv2, runtime_error)
  << "Can't set something to an empty list" << endl;*/
  
  cv2 = cv1;
  for(int i = 0; i < 3; i++){ 
    EXPECT_THAT(cv2.at(i), Eq(i))
    << "data at " << i << " is \"" << cv2.at(i) << "\"" << endl;
  }
  isEmpty = cv2.empty();
  EXPECT_THAT(isEmpty, Eq(false))
  << "isEmpty=\"" << isEmpty << "\"" << endl;

  CircVector<int>& cv1ref = cv1;
  cv1 = cv1ref;
  for(int i = 0; i < 3; i++){ 
    EXPECT_THAT(cv1.at(i), Eq(i))
    << "data at " << i << " is \"" << cv1.at(i) << "\"" << endl;
  }
  cvsize = cv1.size();
  EXPECT_THAT(cvsize, Eq(3))
  << "size=\"" << cvsize << "\"" << endl;
  isEmpty = cv1.empty();
  EXPECT_THAT(isEmpty, Eq(false))
  << "isEmpty=\"" << isEmpty << "\"" << endl;

  EXPECT_THAT(cv1.to_string(), StrEq("[0, 1, 2]"))
  << "stringified= \"" << cv1.to_string() << "\"" << endl;

  for(int i = 0; i < 3; i++){
    EXPECT_THAT(cv1.find(i), Eq(i))
    << "find= \"" << cv1.find(i) << endl;
  }
  EXPECT_THAT(cv1.find(3), Eq(-1))
  << "find= \"" << cv1.find(3) << endl;

  cv2.remove_at(1);
  EXPECT_THAT(cv2.at(0), Eq(0))
  << "data at " << 0 << " is \"" << cv2.at(0) << "\"" << endl;
  EXPECT_THAT(cv2.at(1), Eq(2))
  << "data at " << 1 << " is \"" << cv2.at(1) << "\"" << endl;
  ASSERT_THROW(cv2.remove_at(2), out_of_range)
  << "Out of range lil bro" << endl;


  cv1.remove_at(2);
  EXPECT_THAT(cv1.at(0), Eq(0))
  << "data at " << 0 << " is \"" << cv1.at(0) << "\"" << endl;
  EXPECT_THAT(cv1.at(1), Eq(1))
  << "data at " << 1 << " is \"" << cv1.at(1) << "\"" << endl;
  ASSERT_THROW(cv1.remove_at(2), out_of_range)
  << "Out of range lil bro" << endl;
}

TEST(CircVectorExtras, ExtraTests) {
  CircVector<int> ll = CircVector<int>(5);
  ASSERT_THROW(ll.insert_after(6,1), out_of_range)
  << "Out of range lil bro" << endl;
  ASSERT_THROW(ll.insert_after(-1,1), out_of_range)
  << "Out of range lil bro" << endl;

  for(int i = 0; i < 5; i++){
    ll.push_back(i);
  }
  ll.insert_after(4,5);
  EXPECT_THAT(ll.at(5), Eq(5))
  << "data at " << 5 << " is \"" << ll.at(5) << "\"" << endl;
  ASSERT_THROW(ll.insert_after(6,1), out_of_range)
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