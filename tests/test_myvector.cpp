#include "MyVector.h"
#include <gtest/gtest.h>
#include <stdexcept>
#include <algorithm>
#include <vector>

// ------------------ Constructors ------------------
TEST(MyVectorTest, DefaultConstructor) {
    MyVector<int> v;
    EXPECT_EQ(v.size(), 0);
    EXPECT_EQ(v.capacity(), 0);
    EXPECT_TRUE(v.empty());
}

TEST(MyVectorTest, SizeConstructor) {
    MyVector<int> v(5);
    EXPECT_EQ(v.size(), 5);
}

TEST(MyVectorTest, SizeValueConstructor) {
    MyVector<int> v(3, 42);
    EXPECT_EQ(v.size(), 3);
    EXPECT_EQ(v[0], 42);
    EXPECT_EQ(v[1], 42);
    EXPECT_EQ(v[2], 42);
}

TEST(MyVectorTest, InitializerListConstructor) {
    MyVector<int> v{1, 2, 3};
    EXPECT_EQ(v.size(), 3);
    EXPECT_EQ(v[0], 1);
    EXPECT_EQ(v[2], 3);
}

TEST(MyVectorTest, CopyConstructor) {
    MyVector<int> v{1, 2, 3};
    MyVector<int> copy(v);
    EXPECT_EQ(copy.size(), 3);
    EXPECT_EQ(copy[1], 2);
}

TEST(MyVectorTest, MoveConstructor) {
    MyVector<int> v{1, 2, 3};
    MyVector<int> moved(std::move(v));
    EXPECT_EQ(moved.size(), 3);
    EXPECT_TRUE(v.empty());
}

// ------------------ Assignment ------------------
TEST(MyVectorTest, CopyAssignment) {
    MyVector<int> a{1, 2};
    MyVector<int> b;
    b = a;
    EXPECT_EQ(b.size(), 2);
    EXPECT_EQ(b[0], 1);
}

TEST(MyVectorTest, MoveAssignment) {
    MyVector<int> a{1, 2};
    MyVector<int> b;
    b = std::move(a);
    EXPECT_EQ(b.size(), 2);
    EXPECT_TRUE(a.empty());
}

// ------------------ Element Access ------------------
TEST(MyVectorTest, AtAndOperator) {
    MyVector<int> v{1, 2};
    EXPECT_EQ(v.at(0), 1);
    EXPECT_EQ(v[1], 2);
    EXPECT_THROW(v.at(2), std::out_of_range);
}

TEST(MyVectorTest, FrontBackData) {
    MyVector<int> v{5, 10};
    EXPECT_EQ(v.front(), 5);
    EXPECT_EQ(v.back(), 10);
    EXPECT_EQ(v.data()[1], 10);
}

// ------------------ Modifiers ------------------
TEST(MyVectorTest, PushBackAndPopBack) {
    MyVector<int> v;
    v.push_back(1);
    v.push_back(2);
    EXPECT_EQ(v.size(), 2);
    v.pop_back();
    EXPECT_EQ(v.size(), 1);
    EXPECT_EQ(v[0], 1);
}

TEST(MyVectorTest, ClearAndResize) {
    MyVector<int> v{1, 2, 3};
    v.clear();
    EXPECT_EQ(v.size(), 0);
    v.resize(5, 42);
    EXPECT_EQ(v.size(), 5);
    EXPECT_EQ(v[0], 42);
}

TEST(MyVectorTest, ReserveAndShrinkToFit) {
    MyVector<int> v;
    v.reserve(100);
    EXPECT_GE(v.capacity(), 100);
    v.push_back(1);
    v.push_back(2);
    v.shrink_to_fit();
    EXPECT_EQ(v.capacity(), v.size());
}

// ------------------ Insert/Emplace ------------------
TEST(MyVectorTest, Insert) {
    MyVector<int> v{1, 3};
    v.insert(v.begin() + 1, 2);
    EXPECT_EQ(v[1], 2);
    EXPECT_EQ(v.size(), 3);
}

TEST(MyVectorTest, EmplaceAndEmplaceBack) {
    MyVector<std::pair<int,int>> v;
    v.emplace_back(1,2);
    auto it = v.emplace(v.begin(), 0, 0);
    EXPECT_EQ(it->first, 0);
    EXPECT_EQ(v.back().second, 2);
}

// ------------------ Swap ------------------
TEST(MyVectorTest, SwapVectors) {
    MyVector<int> a{1,2}, b{3};
    a.swap(b);
    EXPECT_EQ(a.size(), 1);
    EXPECT_EQ(a[0], 3);
    EXPECT_EQ(b.size(), 2);
    EXPECT_EQ(b[1], 2);
}

// ------------------ Comparison Operators ------------------
TEST(MyVectorTest, ComparisonOperators) {
    MyVector<int> a{1,2}, b{1,2}, c{1,3};
    EXPECT_TRUE(a == b);
    EXPECT_FALSE(a != b);
    EXPECT_TRUE(a < c);
    EXPECT_TRUE(c > a);
    EXPECT_TRUE(a <= b);
    EXPECT_TRUE(a >= b);
}

// ------------------ Iterators ------------------
TEST(MyVectorTest, IteratorRangeFor) {
    MyVector<int> v{1,2,3};
    int sum = 0;
    for(auto it : v) sum += it;
    EXPECT_EQ(sum, 6);
}

TEST(MyVectorTest, ReverseIterator) {
    MyVector<int> v{1,2,3};
    int sum = 0;
    for(auto it = v.rbegin(); it != v.rend(); ++it) sum += *it;
    EXPECT_EQ(sum, 6);
}

// ------------------ Stress Tests ------------------
TEST(MyVectorTest, LargePushBack) {
    MyVector<int> v;
    for(int i=0;i<100000;++i) v.push_back(i);
    EXPECT_EQ(v.size(), 100000);
    EXPECT_EQ(v.back(), 99999);
}

TEST(MyVectorTest, ResizeBeyondCapacity) {
    MyVector<int> v;
    v.resize(1000, 5);
    EXPECT_EQ(v.size(), 1000);
    EXPECT_EQ(v.back(), 5);
}
