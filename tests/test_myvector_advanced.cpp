#include "gtest/gtest.h"
#include "MyVector.h"
#include <stdexcept>
#include <algorithm>
#include <numeric>

// === Exception Handling Tests ===
TEST(MyVectorAdvancedTest, AtThrowsOutOfRange)
{
    MyVector<int> vec(5, 10);
    EXPECT_NO_THROW(vec.at(4));
    EXPECT_THROW(vec.at(5), std::out_of_range);
}

TEST(MyVectorAdvancedTest, ReserveBeyondMaxSizeThrows)
{
    MyVector<int> vec;
    EXPECT_THROW(vec.reserve(vec.max_size() + 1), std::length_error);
}

// === Move Semantics Edge Cases ===
TEST(MyVectorAdvancedTest, MoveEmptyVector)
{
    MyVector<int> emptyVec;
    MyVector<int> movedVec(std::move(emptyVec));
    EXPECT_EQ(movedVec.size(), 0);
    EXPECT_EQ(movedVec.capacity(), 0);
}

TEST(MyVectorAdvancedTest, MoveAssignmentSelf)
{
    MyVector<int> vec(5, 42);
    vec = std::move(vec);
    EXPECT_EQ(vec.size(), 5);
    EXPECT_EQ(vec[0], 42);
}

// === Stress / Performance Tests ===
TEST(MyVectorAdvancedTest, LargePushBack)
{
    MyVector<int> vec;
    const size_t n = 1000000;
    for (size_t i = 0; i < n; i++)
    {
        vec.push_back(static_cast<int>(i));
    }
    EXPECT_EQ(vec.size(), n);
    EXPECT_EQ(vec[0], 0);
    EXPECT_EQ(vec[n - 1], static_cast<int>(n - 1));
}

TEST(MyVectorAdvancedTest, InsertEmplaceMiddle)
{
    MyVector<int> vec{1, 2, 3, 4, 5};
    vec.insert(vec.begin() + 2, 42);
    EXPECT_EQ(vec[2], 42);
    vec.emplace(vec.begin() + 3, 99);
    EXPECT_EQ(vec[3], 99);
}

// === Clear, Resize, and Shrink ===
TEST(MyVectorAdvancedTest, ClearAndResizeLarge)
{
    MyVector<int> vec(1000, 1);
    vec.clear();
    EXPECT_EQ(vec.size(), 0);
    vec.resize(500, 5);
    EXPECT_EQ(vec.size(), 500);
    EXPECT_EQ(vec[0], 5);
}

TEST(MyVectorAdvancedTest, ShrinkToFitReducesCapacity)
{
    MyVector<int> vec(1000, 1);
    vec.resize(100);
    size_t oldCapacity = vec.capacity();
    vec.shrink_to_fit();
    EXPECT_EQ(vec.size(), 100);
    EXPECT_LT(vec.capacity(), oldCapacity);
}

// === Comparison Operator Edge Cases ===
TEST(MyVectorAdvancedTest, ComparisonDifferentLengths)
{
    MyVector<int> a{1, 2, 3};
    MyVector<int> b{1, 2, 3, 4};
    EXPECT_TRUE(a < b);
    EXPECT_TRUE(b > a);
    EXPECT_FALSE(a > b);
    EXPECT_FALSE(b < a);
    EXPECT_TRUE(a <= b);
    EXPECT_TRUE(b >= a);
}

// === Allocator Tests ===
TEST(MyVectorAdvancedTest, GetAllocatorWorks)
{
    MyVector<int> vec;
    auto alloc = vec.get_allocator();
    int *p = alloc.allocate(5);
    for (int i = 0; i < 5; i++)
        p[i] = i;
    for (int i = 0; i < 5; i++)
        EXPECT_EQ(p[i], i);
    alloc.deallocate(p, 5);
}

// === Iterator Edge Cases ===
TEST(MyVectorAdvancedTest, IteratorRangeFor)
{
    MyVector<int> vec{1, 2, 3, 4, 5};
    int sum = 0;
    for (auto val : vec)
        sum += val;
    EXPECT_EQ(sum, 15);
}

TEST(MyVectorAdvancedTest, ReverseIterator)
{
    MyVector<int> vec{1, 2, 3, 4, 5};
    int sum = 0;
    for (auto it = vec.rbegin(); it != vec.rend(); ++it)
        sum += *it;
    EXPECT_EQ(sum, 15);
}

// === Pop Back From Empty Vector ===
TEST(MyVectorAdvancedTest, PopBackEmptyVectorDoesNothing)
{
    MyVector<int> vec;
    EXPECT_NO_THROW(vec.pop_back());
    EXPECT_EQ(vec.size(), 0);
}

// === Multiple Push/Pop and Resize Cycles ===
TEST(MyVectorAdvancedTest, PushPopResizeCycles)
{
    MyVector<int> vec;
    for (int cycle = 0; cycle < 100; ++cycle)
    {
        for (int i = 0; i < 100; i++)
            vec.push_back(i);
        EXPECT_EQ(vec.size(), 100);
        for (int i = 0; i < 50; i++)
            vec.pop_back();
        EXPECT_EQ(vec.size(), 50);
        vec.resize(75, -1);
        EXPECT_EQ(vec.size(), 75);
        vec.clear();
        EXPECT_EQ(vec.size(), 0);
    }
}

// === Emplace Back Performance ===
TEST(MyVectorAdvancedTest, EmplaceBackStress)
{
    struct TestStruct
    {
        int a;
        double b;
        std::string s;
        TestStruct() = default;
        TestStruct(int a_, double b_, std::string s_) : a(a_), b(b_), s(s_) {}
    };
    MyVector<TestStruct> vec;
    for (int i = 0; i < 100000; ++i)
    {
        vec.emplace_back(i, i * 0.5, "test");
    }
    EXPECT_EQ(vec.size(), 100000);
    EXPECT_EQ(vec[99999].s, "test");
}