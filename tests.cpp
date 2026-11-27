#include <gtest/gtest.h>

#include "includes/DynamicArray.hpp"
#include "includes/ArraySequence.hpp"
#include "includes/HashTable.hpp"

#define INF 1000000000000000
#define WIN 1000000000000001
#define LOSE -1000000000000001

#include <gtest/gtest.h>
#include <memory>
#include <string>

#include "includes/DynamicArray.hpp"
#include "includes/ArraySequence.hpp"


TEST(DynamicArrayTest, EmptyArray){

    DynamicArray<int> arr(0);

    EXPECT_EQ(arr.get_size(), 0);

}

TEST(DynamicArrayTest, Constructor){

    DynamicArray<int> arr(5);

    EXPECT_EQ(arr.get_size(), 5);

    for (int i = 0; i < 5; ++i){

        EXPECT_EQ(arr[i], 0);

    }

}

TEST(DynamicArrayTest, ConstructorFromItems){

    int items[] = {10, 20, 30};

    DynamicArray<int> arr(items, 3);

    EXPECT_EQ(arr.get_size(), 3);
    EXPECT_EQ(arr[0], 10);
    EXPECT_EQ(arr[1], 20);
    EXPECT_EQ(arr[2], 30);

}

TEST(DynamicArrayTest, GetAndSet){

    DynamicArray<int> arr(3);

    arr.set(0, 10);
    arr.set(1, 20);
    arr.set(2, 30);

    EXPECT_EQ(arr.get(0), 10);
    EXPECT_EQ(arr.get(1), 20);
    EXPECT_EQ(arr.get(2), 30);

}

TEST(DynamicArrayTest, ResizeIncrease){

    int items[] = {10, 20, 30};

    DynamicArray<int> arr(items, 3);

    arr.resize(6);

    EXPECT_EQ(arr.get_size(), 6);

    EXPECT_EQ(arr[0], 10);
    EXPECT_EQ(arr[1], 20);
    EXPECT_EQ(arr[2], 30);

    EXPECT_EQ(arr[3], 0);
    EXPECT_EQ(arr[4], 0);
    EXPECT_EQ(arr[5], 0);

}

TEST(DynamicArrayTest, ResizeDecrease){

    int items[] = {10, 20, 30, 40};

    DynamicArray<int> arr(items, 4);

    arr.resize(2);

    EXPECT_EQ(arr.get_size(), 2);
    EXPECT_EQ(arr[0], 10);
    EXPECT_EQ(arr[1], 20);

    EXPECT_THROW(arr[2], index_out_of_range);

}

TEST(DynamicArrayTest, ResizeToZero){

    DynamicArray<int> arr(5);

    arr.resize(0);

    EXPECT_EQ(arr.get_size(), 0);
    EXPECT_THROW(arr[0], index_out_of_range);

    arr.resize(2);

    EXPECT_EQ(arr.get_size(), 2);
    EXPECT_EQ(arr[0], 0);

}

TEST(DynamicArrayTest, Append){

    DynamicArray<int> arr(0);

    arr.append(10);
    arr.append(20);
    arr.append(30);

    EXPECT_EQ(arr.get_size(), 3);

    EXPECT_EQ(arr[0], 10);
    EXPECT_EQ(arr[1], 20);
    EXPECT_EQ(arr[2], 30);

}

TEST(DynamicArrayTest, CopyConstructor){

    int items[] = {10, 20, 30};

    DynamicArray<int> arr(items, 3);
    DynamicArray<int> copy(arr);

    copy[0] = 100;

    EXPECT_EQ(arr[0], 10);
    EXPECT_EQ(copy[0], 100);
    EXPECT_EQ(copy.get_size(), 3);

}

TEST(DynamicArrayTest, CopyAssignment){

    DynamicArray<int> arr(3);

    arr[0] = 10;
    arr[1] = 20;
    arr[2] = 30;

    DynamicArray<int> copy(1);

    copy = arr;
    copy[1] = 100;

    EXPECT_EQ(copy.get_size(), 3);
    EXPECT_EQ(arr[1], 20);
    EXPECT_EQ(copy[1], 100);

}

TEST(DynamicArrayTest, SelfAssignment){

    DynamicArray<int> arr(2);

    arr[0] = 10;
    arr[1] = 20;

    arr = arr;

    EXPECT_EQ(arr.get_size(), 2);
    EXPECT_EQ(arr[0], 10);
    EXPECT_EQ(arr[1], 20);

}

TEST(DynamicArrayTest, OperatorPlus){

    int items1[] = {1, 2};
    int items2[] = {3, 4, 5};

    DynamicArray<int> arr1(items1, 2);
    DynamicArray<int> arr2(items2, 3);

    DynamicArray<int> res = arr1 + arr2;

    ASSERT_EQ(res.get_size(), 5);

    for (int i = 0; i < 5; ++i){

        EXPECT_EQ(res[i], i + 1);

    }

}

TEST(DynamicArrayTest, ConstOperator){

    int items[] = {10, 20, 30};

    const DynamicArray<int> arr(items, 3);

    const int& value = arr[1];

    EXPECT_EQ(value, 20);
    EXPECT_EQ(&arr[1], &value);

}

TEST(DynamicArrayTest, Exceptions){

    DynamicArray<int> arr(3);

    EXPECT_THROW(arr.get(-1), index_out_of_range);
    EXPECT_THROW(arr.get(3), index_out_of_range);

    EXPECT_THROW(arr.set(-1, 10), index_out_of_range);
    EXPECT_THROW(arr.set(3, 10), index_out_of_range);

    EXPECT_THROW(arr[-1], index_out_of_range);
    EXPECT_THROW(arr[3], index_out_of_range);

}

TEST(ArraySequenceTest, EmptySequence){

    ArraySequence<int> seq;

    EXPECT_EQ(seq.get_length(), 0);
    EXPECT_EQ(seq.get_capacity(), 0);

    EXPECT_THROW(seq.get_first(), empty_container);
    EXPECT_THROW(seq.get_last(), empty_container);

}

TEST(ArraySequenceTest, Constructor){

    ArraySequence<int> seq(5);

    EXPECT_EQ(seq.get_length(), 5);
    EXPECT_EQ(seq.get_capacity(), 5);

    for (int i = 0; i < 5; ++i){

        EXPECT_EQ(seq[i], 0);

    }

}

TEST(ArraySequenceTest, ConstructorFromItems){

    int items[] = {10, 20, 30};

    ArraySequence<int> seq(items, 3);

    EXPECT_EQ(seq.get_length(), 3);
    EXPECT_EQ(seq.get_capacity(), 3);

    EXPECT_EQ(seq.get_first(), 10);
    EXPECT_EQ(seq.get_last(), 30);
    EXPECT_EQ(seq.get(1), 20);

}

TEST(ArraySequenceTest, ConstructorFromDynamicArray){

    int items[] = {10, 20, 30};

    DynamicArray<int> arr(items, 3);
    ArraySequence<int> seq(arr);

    EXPECT_EQ(seq.get_length(), 3);
    EXPECT_EQ(seq.get_capacity(), 3);

    EXPECT_EQ(seq[0], 10);
    EXPECT_EQ(seq[1], 20);
    EXPECT_EQ(seq[2], 30);

}

TEST(ArraySequenceTest, Append){

    ArraySequence<int> seq;

    seq.append(10);
    seq.append(20);
    seq.append(30);

    ASSERT_EQ(seq.get_length(), 3);

    EXPECT_EQ(seq[0], 10);
    EXPECT_EQ(seq[1], 20);
    EXPECT_EQ(seq[2], 30);

}

TEST(ArraySequenceTest, Prepend){

    ArraySequence<int> seq;

    seq.prepend(10);
    seq.prepend(20);
    seq.prepend(30);

    ASSERT_EQ(seq.get_length(), 3);
    EXPECT_EQ(seq.get_capacity(), 4);

    EXPECT_EQ(seq[0], 30);
    EXPECT_EQ(seq[1], 20);
    EXPECT_EQ(seq[2], 10);

}

TEST(ArraySequenceTest, InsertAt){

    ArraySequence<int> seq;

    seq.append(10);
    seq.append(30);

    seq.insert_at(20, 1);

    ASSERT_EQ(seq.get_length(), 3);
    EXPECT_EQ(seq.get_capacity(), 4);

    EXPECT_EQ(seq[0], 10);
    EXPECT_EQ(seq[1], 20);
    EXPECT_EQ(seq[2], 30);

}

TEST(ArraySequenceTest, InsertAtBorders){

    ArraySequence<int> seq;

    seq.insert_at(20, 0);
    seq.insert_at(10, 0);
    seq.insert_at(30, 2);

    ASSERT_EQ(seq.get_length(), 3);

    EXPECT_EQ(seq[0], 10);
    EXPECT_EQ(seq[1], 20);
    EXPECT_EQ(seq[2], 30);

}

TEST(ArraySequenceTest, GetAndSet){

    ArraySequence<int> seq(3);

    seq.set(0, 10);
    seq.set(1, 20);
    seq[2] = 30;

    EXPECT_EQ(seq.get(0), 10);
    EXPECT_EQ(seq.get(1), 20);
    EXPECT_EQ(seq.get(2), 30);

}