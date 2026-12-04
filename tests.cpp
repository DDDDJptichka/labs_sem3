#include <gtest/gtest.h>
#include <memory>
#include <string>
#include <tuple>

#include "includes/DynamicArray.hpp"
#include "includes/ArraySequence.hpp"
#include "includes/HashTable.hpp"
#include "Includes/Graph.hpp"
#include "Includes/Command.hpp"
#include "Includes/Tape.hpp"
#include "Includes/TuringMachine.hpp"
#include "Includes/GraphAlgorithms.hpp"

struct NonComparableEdge{
    
    int value;

};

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

TEST(TestGraph, CreateEmptyGraph){
    
    Graph<size_t, int, int> graph;

    EXPECT_EQ(graph.get_vertex_count(), 0);
    EXPECT_EQ(graph.get_edge_count(), 0);

}

TEST(TestGraph, AddVertices){
   
    Graph<size_t, int, int> graph;

    EXPECT_NO_THROW(graph.add_vertex(0, 10));
    EXPECT_NO_THROW(graph.add_vertex(1, 20));
    EXPECT_NO_THROW(graph.add_vertex(2, 30));
    EXPECT_EQ(graph.get_vertex_count(), 3);

}

TEST(TestGraph, AddVerticesWithEqualValues){
    
    Graph<size_t, int, int> graph;

    size_t a = 0;
    graph.add_vertex(a, 10);
    size_t b = 1;
    graph.add_vertex(b, 10);

    EXPECT_EQ(graph.get_vertex(a), graph.get_vertex(b));
    EXPECT_EQ(graph.get_vertex_count(), 2);
    EXPECT_NO_THROW(graph.add_edge(a, b, 7));
    EXPECT_EQ(graph.get_edge_count(), 1);

}

TEST(TestGraph, VertexIdCanBeReusedAfterRemoval){

    Graph<size_t, int, int> graph;

    size_t a = 0;
    size_t b = 1;

    graph.add_vertex(a, 10);
    graph.add_vertex(b, 20);

    EXPECT_THROW(graph.add_vertex(a, 30), vertex_already_exists);
    EXPECT_EQ(graph.get_vertex(a), 10);
    EXPECT_EQ(graph.get_vertex_count(), 2);

    graph.remove_vertex(a);
    EXPECT_FALSE(graph.contains_vertex(a));
    EXPECT_THROW(graph.add_edge(b, a, 1), vertex_doesnt_exist);

    EXPECT_NO_THROW(graph.add_vertex(a, 30));
    EXPECT_EQ(graph.get_vertex(a), 30);
    EXPECT_EQ(graph.get_vertex_count(), 2);

}

TEST(TestGraph, DirectedEdge){
    
    Graph<size_t, int, int> graph;
    size_t a = 0;
    graph.add_vertex(a, 10);
    size_t b = 1;
    graph.add_vertex(b, 20);
    graph.add_edge(a, b, 5);

    EXPECT_THROW(graph.remove_edge(b, a, 5), edge_doesnt_exist);
    EXPECT_EQ(graph.get_edge_count(), 1);
    EXPECT_NO_THROW(graph.remove_edge(a, b, 5));
    EXPECT_EQ(graph.get_edge_count(), 0);

}

TEST(TestGraph, SelfLoop){
    
    Graph<size_t, int, int> graph;
    size_t a = 0;
    graph.add_vertex(a, 10);

    EXPECT_NO_THROW(graph.add_edge(a, a, 5));
    EXPECT_EQ(graph.get_edge_count(), 1);
    EXPECT_EQ(graph.get_vertex_count(), 1);

    graph.remove_edge(a, a, 5);
    EXPECT_EQ(graph.get_edge_count(), 0);
    EXPECT_EQ(graph.get_vertex_count(), 1);

}

TEST(TestGraph, AddIdenticalEdges){
    
    Graph<size_t, int, int> graph;
    size_t a = 0;
    graph.add_vertex(a, 10);
    size_t b = 1;
    graph.add_vertex(b, 20);

    graph.add_edge(a, b, 5);
    graph.add_edge(a, b, 5);

    EXPECT_EQ(graph.get_edge_count(), 2);
    EXPECT_NO_THROW(graph.remove_edge(a, b, 5));
    EXPECT_EQ(graph.get_edge_count(), 1);
    EXPECT_NO_THROW(graph.remove_edge(a, b, 5));
    EXPECT_EQ(graph.get_edge_count(), 0);

}

TEST(TestGraph, AddEdgeWithMissingVertex){
    
    Graph<size_t, int, int> graph;
    size_t a = 0;
    graph.add_vertex(a, 10);

    EXPECT_THROW(graph.add_edge(999, a, 5), vertex_doesnt_exist);
    EXPECT_THROW(graph.add_edge(a, 999, 5), vertex_doesnt_exist);
    EXPECT_EQ(graph.get_edge_count(), 0);
    EXPECT_EQ(graph.get_vertex_count(), 1);

}

TEST(TestGraph, RemoveEdge){

    Graph<size_t, int, int> graph;
    size_t a = 0;
    graph.add_vertex(a, 10);
    size_t b = 1;
    graph.add_vertex(b, 20);
    graph.add_edge(a, b, 5);

    EXPECT_NO_THROW(graph.remove_edge(a, b, 5));
    EXPECT_EQ(graph.get_edge_count(), 0);
    EXPECT_EQ(graph.get_vertex_count(), 2);
    EXPECT_THROW(graph.remove_edge(a, b, 5), edge_doesnt_exist);

}

TEST(TestGraph, RemoveSpecificParallelEdge){

    Graph<size_t, int, int> graph;
    size_t a = 0;
    graph.add_vertex(a, 10);
    size_t b = 1;
    graph.add_vertex(b, 20);
    graph.add_edge(a, b, 5);
    graph.add_edge(a, b, 6);
    graph.add_edge(a, b, 7);

    EXPECT_EQ(graph.get_edge_count(), 3);

    EXPECT_NO_THROW(graph.remove_edge(a, b, 6));
    EXPECT_EQ(graph.get_edge_count(), 2);
    EXPECT_THROW(graph.remove_edge(a, b, 6), edge_doesnt_exist);
    EXPECT_NO_THROW(graph.remove_edge(a, b, 5));
    EXPECT_NO_THROW(graph.remove_edge(a, b, 7));
    EXPECT_EQ(graph.get_edge_count(), 0);

}

TEST(TestGraph, RemoveEdgeDoesNotRemoveReverseEdge){

    Graph<size_t, int, int> graph;
    size_t a = 0;
    graph.add_vertex(a, 10);
    size_t b = 1;
    graph.add_vertex(b, 20);
    graph.add_edge(a, b, 5);
    graph.add_edge(b, a, 5);

    graph.remove_edge(a, b, 5);
    EXPECT_EQ(graph.get_edge_count(), 1);
    EXPECT_NO_THROW(graph.remove_edge(b, a, 5));
    EXPECT_EQ(graph.get_edge_count(), 0);

}

TEST(TestGraph, RemoveEdgeWithMissingVertex){

    Graph<size_t, int, int> graph;
    size_t a = 0;
    graph.add_vertex(a, 10);

    EXPECT_THROW(graph.remove_edge(999, a, 5), vertex_doesnt_exist);
    EXPECT_THROW(graph.remove_edge(a, 999, 5), vertex_doesnt_exist);
    EXPECT_EQ(graph.get_edge_count(), 0);

}

TEST(TestGraph, RemoveMissingEdge){

    Graph<size_t, int, int> graph;
    size_t a = 0;
    graph.add_vertex(a, 10);
    size_t b = 1;
    graph.add_vertex(b, 20);
    size_t c = 2;
    graph.add_vertex(c, 30);

    EXPECT_THROW(graph.remove_edge(a, b, 5), edge_doesnt_exist);

    graph.add_edge(a, b, 5);

    EXPECT_THROW(graph.remove_edge(a, b, 99), edge_doesnt_exist);
    EXPECT_THROW(graph.remove_edge(a, c, 5), edge_doesnt_exist);
    EXPECT_EQ(graph.get_edge_count(), 1);

    graph.remove_edge(a, b, 5);
    EXPECT_EQ(graph.get_edge_count(), 0);

}

TEST(TestGraph, RemoveIsolatedVertex){

    Graph<size_t, int, int> graph;
    size_t a = 0;
    graph.add_vertex(a, 10);

    EXPECT_NO_THROW(graph.remove_vertex(a));
    EXPECT_EQ(graph.get_vertex_count(), 0);
    EXPECT_EQ(graph.get_edge_count(), 0);
    EXPECT_THROW(graph.remove_vertex(a), vertex_doesnt_exist);

}

TEST(TestGraph, RemoveMissingVertex){

    Graph<size_t, int, int> graph;
    size_t a = 0;
    graph.add_vertex(a, 10);
    size_t b = 1;
    graph.add_vertex(b, 20);
    graph.add_edge(a, b, 5);

    EXPECT_THROW(graph.remove_vertex(999), vertex_doesnt_exist);
    EXPECT_EQ(graph.get_vertex_count(), 2);
    EXPECT_EQ(graph.get_edge_count(), 1);

}

TEST(TestGraph, RemoveVertexWithOutgoingEdges){

    Graph<size_t, int, int> graph;
    size_t a = 0;
    graph.add_vertex(a, 10);
    size_t b = 1;
    graph.add_vertex(b, 20);
    size_t c = 2;
    graph.add_vertex(c, 30);
    graph.add_edge(a, b, 5);
    graph.add_edge(a, c, 6);
    graph.add_edge(b, c, 7);

    graph.remove_vertex(a);
    EXPECT_EQ(graph.get_vertex_count(), 2);
    EXPECT_EQ(graph.get_edge_count(), 1);
    EXPECT_NO_THROW(graph.remove_edge(b, c, 7));
    EXPECT_EQ(graph.get_edge_count(), 0);

}

TEST(TestGraph, RemoveVertexWithIncomingEdges){

    Graph<size_t, int, int> graph;
    size_t a = 0;
    graph.add_vertex(a, 10);
    size_t b = 1;
    graph.add_vertex(b, 20);
    size_t c = 2;
    graph.add_vertex(c, 30);
    graph.add_edge(a, b, 5);
    graph.add_edge(c, b, 6);
    graph.add_edge(a, c, 7);

    graph.remove_vertex(b);
    EXPECT_EQ(graph.get_vertex_count(), 2);
    EXPECT_EQ(graph.get_edge_count(), 1);
    EXPECT_NO_THROW(graph.remove_edge(a, c, 7));
    EXPECT_EQ(graph.get_edge_count(), 0);

}

TEST(TestGraph, RemoveVertexWithConsecutiveParallelIncomingEdges){

    Graph<size_t, int, int> graph;
    size_t a = 0;
    graph.add_vertex(a, 10);
    size_t b = 1;
    graph.add_vertex(b, 20);
    size_t c = 2;
    graph.add_vertex(c, 30);
    graph.add_edge(a, b, 1);
    graph.add_edge(a, b, 2);
    graph.add_edge(a, b, 3);
    graph.add_edge(a, c, 4);
    graph.add_edge(a, b, 5);

    graph.remove_vertex(b);
    EXPECT_EQ(graph.get_vertex_count(), 2);
    EXPECT_EQ(graph.get_edge_count(), 1);
    EXPECT_NO_THROW(graph.remove_edge(a, c, 4));
    EXPECT_EQ(graph.get_edge_count(), 0);

}

TEST(TestGraph, RemoveVertexWithSelfLoopAndOtherEdges){

    Graph<size_t, int, int> graph;
    size_t a = 0;
    graph.add_vertex(a, 10);
    size_t b = 1;
    graph.add_vertex(b, 20);
    size_t c = 2;
    graph.add_vertex(c, 30);
    graph.add_edge(a, a, 1);
    graph.add_edge(a, a, 2);
    graph.add_edge(a, b, 3);
    graph.add_edge(c, a, 4);
    graph.add_edge(b, c, 5);

    graph.remove_vertex(a);
    EXPECT_EQ(graph.get_vertex_count(), 2);
    EXPECT_EQ(graph.get_edge_count(), 1);
    EXPECT_NO_THROW(graph.remove_edge(b, c, 5));
    EXPECT_EQ(graph.get_edge_count(), 0);

}

TEST(TestGraph, RemoveVertexAfterIdGap){

    Graph<size_t, int, int> graph;
    size_t a = 0;
    graph.add_vertex(a, 10);
    size_t b = 1;
    graph.add_vertex(b, 20);
    size_t c = 2;
    graph.add_vertex(c, 30);
    size_t d = 3;
    graph.add_vertex(d, 40);
    graph.remove_vertex(b);
    graph.add_edge(c, a, 1);
    graph.add_edge(d, a, 2);
    graph.add_edge(c, d, 3);

    graph.remove_vertex(a);
    EXPECT_EQ(graph.get_vertex_count(), 2);
    EXPECT_EQ(graph.get_edge_count(), 1);
    EXPECT_NO_THROW(graph.remove_edge(c, d, 3));
    EXPECT_EQ(graph.get_edge_count(), 0);

}

TEST(TestGraph, RemoveAllVertices){

    Graph<size_t, int, int> graph;
    size_t a = 0;
    graph.add_vertex(a, 10);
    size_t b = 1;
    graph.add_vertex(b, 20);
    graph.add_edge(a, b, 1);
    graph.add_edge(b, a, 2);
    graph.add_edge(b, b, 3);

    graph.remove_vertex(a);
    graph.remove_vertex(b);

    EXPECT_EQ(graph.get_vertex_count(), 0);
    EXPECT_EQ(graph.get_edge_count(), 0);
    size_t c = 2;
    graph.add_vertex(c, 30);
    EXPECT_TRUE(graph.contains_vertex(c));
    EXPECT_NO_THROW(graph.add_edge(c, c, 4));
    EXPECT_EQ(graph.get_edge_count(), 1);

}

TEST(TestGraph, CustomVertexAndEdgeTypes){

    Graph<size_t, std::string, Command> graph;
    size_t a = 0;
    graph.add_vertex(a, "S0");
    size_t b = 1;
    graph.add_vertex(b, "S1");

    Command cmd1{'a', 'b', Direction::R};
    Command cmd2{'b', 'b', Direction::R};
    Command cmd3{'a', 'a', Direction::R};
    Command cmd4{'a', 'b', Direction::L};

    graph.add_edge(a, b, cmd1);
    graph.add_edge(a, b, cmd2);
    graph.add_edge(a, b, cmd3);
    graph.add_edge(a, b, cmd4);

    EXPECT_NO_THROW(graph.remove_edge(a, b, cmd1));
    EXPECT_THROW(graph.remove_edge(a, b, cmd1), edge_doesnt_exist);
    EXPECT_EQ(graph.get_edge_count(), 3);
    EXPECT_NO_THROW(graph.remove_edge(a, b, cmd2));
    EXPECT_NO_THROW(graph.remove_edge(a, b, cmd3));
    EXPECT_NO_THROW(graph.remove_edge(a, b, cmd4));
    EXPECT_EQ(graph.get_edge_count(), 0);

}

TEST(TestGraph, ManyVerticesAndEdges){

    Graph<size_t, int, int> graph;
    size_t n = 512;

    for (size_t i = 0; i < n; ++i){
        
        graph.add_vertex(i, i);
    
    }

    for (size_t i = 0; i < n; ++i){
        
        graph.add_edge(i, (i + 1) % n, i);
    
    }

    EXPECT_EQ(graph.get_vertex_count(), n);
    EXPECT_EQ(graph.get_edge_count(), n);

    graph.remove_vertex(0);
    EXPECT_EQ(graph.get_vertex_count(), n - 1);
    EXPECT_EQ(graph.get_edge_count(), n - 2);

    for (size_t i = 1; i + 1 < n; ++i){
        
        EXPECT_NO_THROW(graph.remove_edge(i, i + 1, i));
    
    }

    EXPECT_EQ(graph.get_edge_count(), 0);

}

TEST(TestGraph, ContainesVertex){

    Graph<size_t, int, int> graph;
    size_t a = 0;
    graph.add_vertex(a, 10);
    size_t b = 1;
    graph.add_vertex(b, 20);

    EXPECT_TRUE(graph.contains_vertex(a));
    EXPECT_TRUE(graph.contains_vertex(b));

    graph.remove_vertex(a);
    graph.remove_vertex(b);

    EXPECT_FALSE(graph.contains_vertex(a));
    EXPECT_FALSE(graph.contains_vertex(b));

}

TEST(TestGraph, ContainesEdge){

    Graph<size_t, std::string, Command> graph;

    size_t a = 0;
    graph.add_vertex(a, "s1");
    size_t b = 1;
    graph.add_vertex(b, "s2");

    graph.add_edge(a, b, Command('1', '0', Direction::H));
    graph.add_edge(a, b, Command('0', '2', Direction::R));

    EXPECT_TRUE(graph.contains_edge(a, b));
    EXPECT_TRUE(graph.contains_edge(a, b, Command('1', '0', Direction::H)));
    EXPECT_FALSE(graph.contains_edge(a, b, Command('0', '2', Direction::L)));

}

TEST(TestGraph, ContainesRemovedEdge){

    Graph<size_t, std::string, Command> graph;

    size_t a = 0;
    graph.add_vertex(a, "s1");
    size_t b = 1;
    graph.add_vertex(b, "s2");

    graph.add_edge(a, b, Command('1', '0', Direction::H));

    EXPECT_TRUE(graph.contains_edge(a, b));
    EXPECT_TRUE(graph.contains_edge(a, b, Command('1', '0', Direction::H)));

    graph.remove_edge(a, b, Command('1', '0', Direction::H));

    EXPECT_FALSE(graph.contains_edge(a, b));

}

TEST(TestGraph, ContainsEdgeWithMissingVertex){

    Graph<size_t, int, int> graph;

    size_t a = 0;
    graph.add_vertex(a, 10);

    EXPECT_FALSE(graph.contains_edge(a, 999));
    EXPECT_FALSE(graph.contains_edge(999, a));
    EXPECT_FALSE(graph.contains_edge(999, 999));
    EXPECT_FALSE(graph.contains_edge(a, 999, 5));

}

TEST(TestGraph, ContainsDirectedEdge){

    Graph<size_t, int, int> graph;

    size_t a = 0;
    graph.add_vertex(a, 10);
    size_t b = 1;
    graph.add_vertex(b, 20);

    graph.add_edge(a, b, 5);

    EXPECT_TRUE(graph.contains_edge(a, b));
    EXPECT_FALSE(graph.contains_edge(b, a));
    EXPECT_FALSE(graph.contains_edge(b, a, 5));

}

TEST(TestGraph, ContainsSelfLoop){

    Graph<size_t, int, int> graph;

    size_t a = 0;
    graph.add_vertex(a, 10);

    EXPECT_FALSE(graph.contains_edge(a, a));

    graph.add_edge(a, a, 5);

    EXPECT_TRUE(graph.contains_edge(a, a));
    EXPECT_TRUE(graph.contains_edge(a, a, 5));
    EXPECT_FALSE(graph.contains_edge(a, a, 10));

}

TEST(TestGraph, ContainsEdgeWithZeroValue){

    Graph<size_t, int, int> graph;

    size_t a = 0;
    graph.add_vertex(a, 10);
    size_t b = 1;
    graph.add_vertex(b, 20);

    graph.add_edge(a, b, 5);

    EXPECT_TRUE(graph.contains_edge(a, b));
    EXPECT_FALSE(graph.contains_edge(a, b, 0));

    graph.add_edge(a, b, 0);

    EXPECT_TRUE(graph.contains_edge(a, b, 0));

}

TEST(TestGraph, ContainsEdgeAfterVertexRemoval){

    Graph<size_t, int, int> graph;

    size_t a = 0;
    graph.add_vertex(a, 10);
    size_t b = 1;
    graph.add_vertex(b, 20);
    size_t c = 2;
    graph.add_vertex(c, 30);

    graph.add_edge(a, b, 5);
    graph.add_edge(b, c, 10);
    graph.add_edge(a, c, 15);

    graph.remove_vertex(b);

    EXPECT_FALSE(graph.contains_edge(a, b));
    EXPECT_FALSE(graph.contains_edge(b, c));
    EXPECT_TRUE(graph.contains_edge(a, c, 15));

}

TEST(TestGraph, GetVertex){

    Graph<size_t, int, int> graph;

    size_t a = 0;
    graph.add_vertex(a, 10);
    size_t b = 1;
    graph.add_vertex(b, 20);

    EXPECT_EQ(graph.get_vertex(a), 10);
    EXPECT_EQ(graph.get_vertex(b), 20);

}

TEST(TestGraph, GetConstVertex){

    Graph<size_t, int, int> graph;

    size_t a = 0;
    graph.add_vertex(a, 10);

    const auto& const_graph = graph;

    EXPECT_EQ(const_graph.get_vertex(a), 10);

}

TEST(TestGraph, GetVertexCopy){

    Graph<size_t, int, int> graph;

    size_t a = 0;
    graph.add_vertex(a, 10);

    auto value = graph.get_vertex(a);
    value = 100;

    EXPECT_EQ(graph.get_vertex(a), 10);

    graph.remove_vertex(a);

    EXPECT_EQ(value, 100);

}

TEST(TestGraph, GetMissingVertex){

    Graph<size_t, int, int> graph;

    size_t a = 0;
    graph.add_vertex(a, 10);

    EXPECT_THROW(graph.get_vertex(999), vertex_doesnt_exist);

    graph.remove_vertex(a);

    EXPECT_THROW(graph.get_vertex(a), vertex_doesnt_exist);

}

TEST(TestGraph, SetVertex){

    Graph<size_t, int, int> graph;

    size_t a = 0;
    graph.add_vertex(a, 10);
    size_t b = 1;
    graph.add_vertex(b, 20);

    graph.set_vertex(a, 100);

    EXPECT_EQ(graph.get_vertex(a), 100);
    EXPECT_EQ(graph.get_vertex(b), 20);
    EXPECT_EQ(graph.get_vertex_count(), 2);

}

TEST(TestGraph, SetMissingVertex){

    Graph<size_t, int, int> graph;

    EXPECT_THROW(graph.set_vertex(999, 100), vertex_doesnt_exist);

    EXPECT_EQ(graph.get_vertex_count(), 0);

}

TEST(TestGraph, GetVertices){

    Graph<size_t, int, int> graph;

    graph.add_vertex(0, 10);
    graph.add_vertex(1, 20);
    graph.add_vertex(2, 30);

    auto vertices = graph.get_vertices();

    EXPECT_EQ(vertices.get_length(), 3);

    for (size_t i = 0; i < vertices.get_length(); ++i){

        EXPECT_TRUE(graph.contains_vertex(vertices[i].first));
        EXPECT_EQ(vertices[i].second, graph.get_vertex(vertices[i].first));

        for (size_t j = 0; j < i; ++j){

            EXPECT_NE(vertices[i].first, vertices[j].first);

        }

    }

}

TEST(TestGraph, GetVerticesFromEmptyGraph){

    Graph<size_t, int, int> graph;

    EXPECT_EQ(graph.get_vertices().get_length(), 0);

}

TEST(TestGraph, GetVerticesAfterRemoval){

    Graph<size_t, int, int> graph;

    size_t a = 0;
    graph.add_vertex(a, 10);
    size_t b = 1;
    graph.add_vertex(b, 20);
    size_t c = 2;
    graph.add_vertex(c, 30);

    graph.remove_vertex(b);

    auto vertices = graph.get_vertices();

    EXPECT_EQ(vertices.get_length(), 2);

    for (size_t i = 0; i < vertices.get_length(); ++i){

        EXPECT_NE(vertices[i].first, b);
        EXPECT_TRUE(graph.contains_vertex(vertices[i].first));
        EXPECT_EQ(vertices[i].second, graph.get_vertex(vertices[i].first));

    }

}

TEST(TestGraph, GetVerticesCopy){

    Graph<size_t, int, int> graph;

    size_t a = 0;
    graph.add_vertex(a, 10);

    auto vertices = graph.get_vertices();

    vertices[0].second = 100;

    EXPECT_EQ(graph.get_vertex(a), 10);

    graph.remove_vertex(a);

    EXPECT_EQ(vertices[0].first, a);
    EXPECT_EQ(vertices[0].second, 100);

}

TEST(TestGraph, GetEdges){

    Graph<size_t, int, int> graph;

    size_t a = 0;
    graph.add_vertex(a, 10);
    size_t b = 1;
    graph.add_vertex(b, 20);
    size_t c = 2;
    graph.add_vertex(c, 30);

    graph.add_edge(a, b, 1);
    graph.add_edge(a, c, 2);
    graph.add_edge(a, b, 3);
    graph.add_edge(a, b, 4);
    graph.add_edge(b, a, 5);

    auto edges = graph.get_edges(a, b);

    ASSERT_EQ(edges.get_length(), 3);

    EXPECT_EQ(std::get<0>(edges[0]), a);
    EXPECT_EQ(std::get<1>(edges[0]), b);
    EXPECT_EQ(std::get<2>(edges[0]), 1);

    EXPECT_EQ(std::get<0>(edges[1]), a);
    EXPECT_EQ(std::get<1>(edges[1]), b);
    EXPECT_EQ(std::get<2>(edges[1]), 3);

    EXPECT_EQ(std::get<0>(edges[2]), a);
    EXPECT_EQ(std::get<1>(edges[2]), b);
    EXPECT_EQ(std::get<2>(edges[2]), 4);

}

TEST(TestGraph, GetAllOutgoingEdges){

    Graph<size_t, int, int> graph;

    size_t a = 0;
    graph.add_vertex(a, 10);
    size_t b = 1;
    graph.add_vertex(b, 20);
    size_t c = 2;
    graph.add_vertex(c, 30);

    graph.add_edge(a, b, 1);
    graph.add_edge(a, c, 2);
    graph.add_edge(a, b, 3);
    graph.add_edge(a, a, 4);
    graph.add_edge(b, a, 5);

    auto edges = graph.get_edges(a);

    ASSERT_EQ(edges.get_length(), 4);

    EXPECT_EQ(std::get<0>(edges[0]), a);
    EXPECT_EQ(std::get<1>(edges[0]), b);
    EXPECT_EQ(std::get<2>(edges[0]), 1);

    EXPECT_EQ(std::get<0>(edges[1]), a);
    EXPECT_EQ(std::get<1>(edges[1]), c);
    EXPECT_EQ(std::get<2>(edges[1]), 2);

    EXPECT_EQ(std::get<0>(edges[2]), a);
    EXPECT_EQ(std::get<1>(edges[2]), b);
    EXPECT_EQ(std::get<2>(edges[2]), 3);

    EXPECT_EQ(std::get<0>(edges[3]), a);
    EXPECT_EQ(std::get<1>(edges[3]), a);
    EXPECT_EQ(std::get<2>(edges[3]), 4);

}

TEST(TestGraph, GetEdgesWithNullopt){

    Graph<size_t, int, int> graph;

    size_t a = 0;
    graph.add_vertex(a, 10);
    size_t b = 1;
    graph.add_vertex(b, 20);
    size_t c = 2;
    graph.add_vertex(c, 30);

    graph.add_edge(a, b, 5);
    graph.add_edge(a, c, 10);

    auto edges = graph.get_edges(a, std::nullopt);

    ASSERT_EQ(edges.get_length(), 2);

    EXPECT_EQ(std::get<0>(edges[0]), a);
    EXPECT_EQ(std::get<1>(edges[0]), b);
    EXPECT_EQ(std::get<2>(edges[0]), 5);

    EXPECT_EQ(std::get<0>(edges[1]), a);
    EXPECT_EQ(std::get<1>(edges[1]), c);
    EXPECT_EQ(std::get<2>(edges[1]), 10);

    EXPECT_EQ(graph.get_edges(std::nullopt, std::nullopt).get_length(), 2);

}

TEST(TestGraph, GetEdgesWithoutConnection){

    Graph<size_t, int, int> graph;

    size_t a = 0;
    graph.add_vertex(a, 10);
    size_t b = 1;
    graph.add_vertex(b, 20);

    EXPECT_EQ(graph.get_edges().get_length(), 0);
    EXPECT_EQ(graph.get_edges(a, b).get_length(), 0);
    EXPECT_EQ(graph.get_edges(a).get_length(), 0);
    EXPECT_EQ(graph.get_edges(std::nullopt, b).get_length(), 0);

    graph.add_edge(a, b, 5);

    EXPECT_EQ(graph.get_edges(b, a).get_length(), 0);
    EXPECT_EQ(graph.get_edges(b).get_length(), 0);
    EXPECT_EQ(graph.get_edges(std::nullopt, a).get_length(), 0);

}

TEST(TestGraph, GetSelfLoopEdges){

    Graph<size_t, int, int> graph;

    size_t a = 0;
    graph.add_vertex(a, 10);

    graph.add_edge(a, a, 5);
    graph.add_edge(a, a, 10);

    auto edges = graph.get_edges(a, a);

    ASSERT_EQ(edges.get_length(), 2);

    EXPECT_EQ(std::get<0>(edges[0]), a);
    EXPECT_EQ(std::get<1>(edges[0]), a);
    EXPECT_EQ(std::get<2>(edges[0]), 5);

    EXPECT_EQ(std::get<0>(edges[1]), a);
    EXPECT_EQ(std::get<1>(edges[1]), a);
    EXPECT_EQ(std::get<2>(edges[1]), 10);

    EXPECT_EQ(graph.get_edges().get_length(), 2);
    EXPECT_EQ(graph.get_edges(a).get_length(), 2);
    EXPECT_EQ(graph.get_edges(std::nullopt, a).get_length(), 2);

}

TEST(TestGraph, GetIdenticalEdges){

    Graph<size_t, int, int> graph;

    size_t a = 0;
    graph.add_vertex(a, 10);
    size_t b = 1;
    graph.add_vertex(b, 20);

    graph.add_edge(a, b, 5);
    graph.add_edge(a, b, 5);

    auto edges = graph.get_edges(a, b);

    ASSERT_EQ(edges.get_length(), 2);

    EXPECT_EQ(std::get<0>(edges[0]), a);
    EXPECT_EQ(std::get<1>(edges[0]), b);
    EXPECT_EQ(std::get<2>(edges[0]), 5);

    EXPECT_EQ(std::get<0>(edges[1]), a);
    EXPECT_EQ(std::get<1>(edges[1]), b);
    EXPECT_EQ(std::get<2>(edges[1]), 5);

    EXPECT_EQ(edges[0], edges[1]);

    EXPECT_EQ(graph.get_edges().get_length(), 2);
    EXPECT_EQ(graph.get_edges(a).get_length(), 2);
    EXPECT_EQ(graph.get_edges(std::nullopt, b).get_length(), 2);

}

TEST(TestGraph, GetEdgesWithMissingVertex){

    Graph<size_t, int, int> graph;

    size_t a = 0;
    graph.add_vertex(a, 10);

    EXPECT_THROW(graph.get_edges(a, 999), vertex_doesnt_exist);
    EXPECT_THROW(graph.get_edges(999, a), vertex_doesnt_exist);
    EXPECT_THROW(graph.get_edges(999, 999), vertex_doesnt_exist);
    EXPECT_THROW(graph.get_edges(999), vertex_doesnt_exist);
    EXPECT_THROW(graph.get_edges(999, std::nullopt), vertex_doesnt_exist);
    EXPECT_THROW(graph.get_edges(std::nullopt, 999), vertex_doesnt_exist);

}

TEST(TestGraph, GetEdgesCopy){

    Graph<size_t, int, int> graph;

    size_t a = 0;
    graph.add_vertex(a, 10);
    size_t b = 1;
    graph.add_vertex(b, 20);

    graph.add_edge(a, b, 5);

    auto edges = graph.get_edges(a, b);
    auto all_edges = graph.get_edges();

    ASSERT_EQ(edges.get_length(), 1);
    ASSERT_EQ(all_edges.get_length(), 1);

    std::get<2>(edges[0]) = 100;
    std::get<2>(all_edges[0]) = 200;

    EXPECT_TRUE(graph.contains_edge(a, b, 5));
    EXPECT_FALSE(graph.contains_edge(a, b, 100));
    EXPECT_FALSE(graph.contains_edge(a, b, 200));

    graph.remove_edge(a, b, 5);

    EXPECT_EQ(edges.get_length(), 1);
    EXPECT_EQ(std::get<0>(edges[0]), a);
    EXPECT_EQ(std::get<1>(edges[0]), b);
    EXPECT_EQ(std::get<2>(edges[0]), 100);

    EXPECT_EQ(all_edges.get_length(), 1);
    EXPECT_EQ(std::get<0>(all_edges[0]), a);
    EXPECT_EQ(std::get<1>(all_edges[0]), b);
    EXPECT_EQ(std::get<2>(all_edges[0]), 200);

}

TEST(TestGraph, GetEdgesAfterRemoval){

    Graph<size_t, int, int> graph;

    size_t a = 0;
    graph.add_vertex(a, 10);
    size_t b = 1;
    graph.add_vertex(b, 20);
    size_t c = 2;
    graph.add_vertex(c, 30);

    graph.add_edge(a, b, 5);
    graph.add_edge(a, b, 10);
    graph.add_edge(a, c, 15);

    graph.remove_edge(a, b, 5);

    auto edges = graph.get_edges(a);

    ASSERT_EQ(edges.get_length(), 2);

    EXPECT_EQ(std::get<0>(edges[0]), a);
    EXPECT_EQ(std::get<1>(edges[0]), b);
    EXPECT_EQ(std::get<2>(edges[0]), 10);

    EXPECT_EQ(std::get<0>(edges[1]), a);
    EXPECT_EQ(std::get<1>(edges[1]), c);
    EXPECT_EQ(std::get<2>(edges[1]), 15);

    graph.remove_vertex(b);

    edges = graph.get_edges(a);

    ASSERT_EQ(edges.get_length(), 1);

    EXPECT_EQ(std::get<0>(edges[0]), a);
    EXPECT_EQ(std::get<1>(edges[0]), c);
    EXPECT_EQ(std::get<2>(edges[0]), 15);

}

TEST(TestGraph, SetEdge){

    Graph<size_t, int, int> graph;

    size_t a = 0;
    graph.add_vertex(a, 10);
    size_t b = 1;
    graph.add_vertex(b, 20);

    graph.add_edge(a, b, 5);

    graph.set_edge(a, b, 5, 100);

    EXPECT_FALSE(graph.contains_edge(a, b, 5));
    EXPECT_TRUE(graph.contains_edge(a, b, 100));

    EXPECT_EQ(graph.get_edge_count(), 1);
    EXPECT_EQ(graph.get_vertex_count(), 2);

}

TEST(TestGraph, SetParallelEdge){

    Graph<size_t, int, int> graph;

    size_t a = 0;
    graph.add_vertex(a, 10);
    size_t b = 1;
    graph.add_vertex(b, 20);

    graph.add_edge(a, b, 5);
    graph.add_edge(a, b, 10);
    graph.add_edge(a, b, 15);

    graph.set_edge(a, b, 10, 100);

    auto edges = graph.get_edges(a, b);

    ASSERT_EQ(edges.get_length(), 3);

    EXPECT_EQ(std::get<0>(edges[0]), a);
    EXPECT_EQ(std::get<1>(edges[0]), b);
    EXPECT_EQ(std::get<2>(edges[0]), 5);

    EXPECT_EQ(std::get<0>(edges[1]), a);
    EXPECT_EQ(std::get<1>(edges[1]), b);
    EXPECT_EQ(std::get<2>(edges[1]), 100);

    EXPECT_EQ(std::get<0>(edges[2]), a);
    EXPECT_EQ(std::get<1>(edges[2]), b);
    EXPECT_EQ(std::get<2>(edges[2]), 15);

    EXPECT_EQ(graph.get_edge_count(), 3);

}

TEST(TestGraph, SetIdenticalEdge){

    Graph<size_t, int, int> graph;

    size_t a = 0;
    graph.add_vertex(a, 10);
    size_t b = 1;
    graph.add_vertex(b, 20);

    graph.add_edge(a, b, 5);
    graph.add_edge(a, b, 5);

    graph.set_edge(a, b, 5, 100);

    auto edges = graph.get_edges(a, b);

    ASSERT_EQ(edges.get_length(), 2);

    EXPECT_EQ(std::get<0>(edges[0]), a);
    EXPECT_EQ(std::get<1>(edges[0]), b);
    EXPECT_EQ(std::get<2>(edges[0]), 100);

    EXPECT_EQ(std::get<0>(edges[1]), a);
    EXPECT_EQ(std::get<1>(edges[1]), b);
    EXPECT_EQ(std::get<2>(edges[1]), 5);

    EXPECT_EQ(graph.get_edge_count(), 2);

}

TEST(TestGraph, SetDirectedEdge){

    Graph<size_t, int, int> graph;

    size_t a = 0;
    graph.add_vertex(a, 10);
    size_t b = 1;
    graph.add_vertex(b, 20);
    size_t c = 2;
    graph.add_vertex(c, 30);

    graph.add_edge(a, b, 5);
    graph.add_edge(b, a, 5);
    graph.add_edge(a, c, 5);

    graph.set_edge(a, b, 5, 100);

    EXPECT_TRUE(graph.contains_edge(a, b, 100));
    EXPECT_FALSE(graph.contains_edge(a, b, 5));
    EXPECT_TRUE(graph.contains_edge(b, a, 5));
    EXPECT_TRUE(graph.contains_edge(a, c, 5));

}

TEST(TestGraph, SetSelfLoopEdge){

    Graph<size_t, int, int> graph;

    size_t a = 0;
    graph.add_vertex(a, 10);

    graph.add_edge(a, a, 5);

    graph.set_edge(a, a, 5, 100);

    EXPECT_FALSE(graph.contains_edge(a, a, 5));
    EXPECT_TRUE(graph.contains_edge(a, a, 100));

    EXPECT_EQ(graph.get_edge_count(), 1);

}

TEST(TestGraph, SetMissingEdge){

    Graph<size_t, int, int> graph;

    size_t a = 0;
    graph.add_vertex(a, 10);
    size_t b = 1;
    graph.add_vertex(b, 20);

    EXPECT_THROW(graph.set_edge(a, b, 5, 100), edge_doesnt_exist);

    graph.add_edge(a, b, 10);

    EXPECT_THROW(graph.set_edge(a, b, 5, 100), edge_doesnt_exist);

    EXPECT_TRUE(graph.contains_edge(a, b, 10));
    EXPECT_EQ(graph.get_edge_count(), 1);

}

TEST(TestGraph, SetEdgeWithMissingVertex){

    Graph<size_t, int, int> graph;

    size_t a = 0;
    graph.add_vertex(a, 10);

    EXPECT_THROW(graph.set_edge(a, 999, 5, 100), vertex_doesnt_exist);
    EXPECT_THROW(graph.set_edge(999, a, 5, 100), vertex_doesnt_exist);

    EXPECT_EQ(graph.get_edge_count(), 0);

}

TEST(TestGraph, SetEdgeWithCommand){

    Graph<size_t, std::string, Command> graph;

    size_t a = 0;
    graph.add_vertex(a, "s1");
    size_t b = 1;
    graph.add_vertex(b, "s2");

    graph.add_edge(a, b, Command('1', '0', Direction::R));

    graph.set_edge(a, b, Command('1', '0', Direction::R), Command('1', '0', Direction::L));

    EXPECT_FALSE(graph.contains_edge(a, b, Command('1', '0', Direction::R)));
    EXPECT_TRUE(graph.contains_edge(a, b, Command('1', '0', Direction::L)));

    EXPECT_EQ(graph.get_edge_count(), 1);

}

TEST(TestGraph, GetAllEdges){

    Graph<size_t, int, int> graph;

    size_t a = 0;
    graph.add_vertex(a, 10);
    size_t b = 1;
    graph.add_vertex(b, 20);
    size_t c = 2;
    graph.add_vertex(c, 30);

    graph.add_edge(a, b, 5);
    graph.add_edge(b, c, 10);
    graph.add_edge(c, a, 15);

    auto edges = graph.get_edges();

    EXPECT_EQ(edges.get_length(), 3);

    for (size_t i = 0; i < edges.get_length(); ++i){

        auto [from, to, value] = edges[i];

        EXPECT_TRUE(graph.contains_edge(from, to, value));

        for (size_t j = 0; j < i; ++j){

            EXPECT_NE(edges[i], edges[j]);

        }

    }

}

TEST(TestGraph, GetOutgoingEdges){

    Graph<size_t, int, int> graph;

    size_t a = 0;
    graph.add_vertex(a, 10);
    size_t b = 1;
    graph.add_vertex(b, 20);
    size_t c = 2;
    graph.add_vertex(c, 30);

    graph.add_edge(a, b, 5);
    graph.add_edge(a, c, 10);
    graph.add_edge(b, a, 15);

    auto edges = graph.get_edges(a);

    ASSERT_EQ(edges.get_length(), 2);

    EXPECT_EQ(std::get<0>(edges[0]), a);
    EXPECT_EQ(std::get<1>(edges[0]), b);
    EXPECT_EQ(std::get<2>(edges[0]), 5);

    EXPECT_EQ(std::get<0>(edges[1]), a);
    EXPECT_EQ(std::get<1>(edges[1]), c);
    EXPECT_EQ(std::get<2>(edges[1]), 10);

}

TEST(TestGraph, GetIncomingEdges){

    Graph<size_t, int, int> graph;

    size_t a = 0;
    graph.add_vertex(a, 10);
    size_t b = 1;
    graph.add_vertex(b, 20);
    size_t c = 2;
    graph.add_vertex(c, 30);

    graph.add_edge(a, b, 5);
    graph.add_edge(c, b, 10);
    graph.add_edge(b, a, 15);

    auto edges = graph.get_edges(std::nullopt, b);

    EXPECT_EQ(edges.get_length(), 2);

    for (size_t i = 0; i < edges.get_length(); ++i){

        auto [from, to, value] = edges[i];

        EXPECT_EQ(to, b);
        EXPECT_TRUE(graph.contains_edge(from, to, value));

    }

    if (edges.get_length() == 2){

        EXPECT_NE(edges[0], edges[1]);

    }

}

TEST(TestGraph, GetEdgesBetweenVertices){

    Graph<size_t, int, int> graph;

    size_t a = 0;
    graph.add_vertex(a, 10);
    size_t b = 1;
    graph.add_vertex(b, 20);
    size_t c = 2;
    graph.add_vertex(c, 30);

    graph.add_edge(a, b, 5);
    graph.add_edge(a, b, 10);
    graph.add_edge(a, c, 15);
    graph.add_edge(b, a, 20);

    auto edges = graph.get_edges(a, b);

    ASSERT_EQ(edges.get_length(), 2);

    EXPECT_EQ(std::get<0>(edges[0]), a);
    EXPECT_EQ(std::get<1>(edges[0]), b);
    EXPECT_EQ(std::get<2>(edges[0]), 5);

    EXPECT_EQ(std::get<0>(edges[1]), a);
    EXPECT_EQ(std::get<1>(edges[1]), b);
    EXPECT_EQ(std::get<2>(edges[1]), 10);

}

TEST(TestGraph, GetEdgesFromEmptyGraph){

    Graph<size_t, int, int> graph;

    EXPECT_EQ(graph.get_edges().get_length(), 0);

}

TEST(TestGraph, GetVertexDegrees){

    Graph<size_t, int, int> graph;

    size_t a = 0;
    graph.add_vertex(a, 10);
    size_t b = 1;
    graph.add_vertex(b, 20);
    size_t c = 2;
    graph.add_vertex(c, 30);

    graph.add_edge(a, b, 5);
    graph.add_edge(a, c, 10);
    graph.add_edge(b, a, 15);

    EXPECT_EQ(graph.get_out_degree(a), 2);
    EXPECT_EQ(graph.get_in_degree(a), 1);

    EXPECT_EQ(graph.get_out_degree(b), 1);
    EXPECT_EQ(graph.get_in_degree(b), 1);

    EXPECT_EQ(graph.get_out_degree(c), 0);
    EXPECT_EQ(graph.get_in_degree(c), 1);

}

TEST(TestGraph, GetIsolatedVertexDegrees){

    Graph<size_t, int, int> graph;

    size_t a = 0;
    graph.add_vertex(a, 10);

    EXPECT_EQ(graph.get_out_degree(a), 0);
    EXPECT_EQ(graph.get_in_degree(a), 0);

}

TEST(TestGraph, GetDegreesWithParallelEdges){

    Graph<size_t, int, int> graph;

    size_t a = 0;
    graph.add_vertex(a, 10);
    size_t b = 1;
    graph.add_vertex(b, 20);

    graph.add_edge(a, b, 5);
    graph.add_edge(a, b, 5);
    graph.add_edge(a, b, 10);

    EXPECT_EQ(graph.get_out_degree(a), 3);
    EXPECT_EQ(graph.get_in_degree(a), 0);

    EXPECT_EQ(graph.get_out_degree(b), 0);
    EXPECT_EQ(graph.get_in_degree(b), 3);

}

TEST(TestGraph, GetDegreesWithSelfLoop){

    Graph<size_t, int, int> graph;

    size_t a = 0;
    graph.add_vertex(a, 10);

    graph.add_edge(a, a, 5);
    graph.add_edge(a, a, 10);

    EXPECT_EQ(graph.get_out_degree(a), 2);
    EXPECT_EQ(graph.get_in_degree(a), 2);

}

TEST(TestGraph, GetDegreesAfterRemoval){

    Graph<size_t, int, int> graph;

    size_t a = 0;
    graph.add_vertex(a, 10);
    size_t b = 1;
    graph.add_vertex(b, 20);

    graph.add_edge(a, b, 5);
    graph.add_edge(a, b, 10);
    graph.add_edge(b, a, 15);

    graph.remove_edge(a, b, 5);

    EXPECT_EQ(graph.get_out_degree(a), 1);
    EXPECT_EQ(graph.get_in_degree(b), 1);

    graph.remove_vertex(b);

    EXPECT_EQ(graph.get_out_degree(a), 0);
    EXPECT_EQ(graph.get_in_degree(a), 0);

}

TEST(TestGraph, GetDegreesOfMissingVertex){

    Graph<size_t, int, int> graph;

    size_t a = 0;
    graph.add_vertex(a, 10);

    EXPECT_THROW(graph.get_out_degree(999), vertex_doesnt_exist);
    EXPECT_THROW(graph.get_in_degree(999), vertex_doesnt_exist);

    graph.remove_vertex(a);

    EXPECT_THROW(graph.get_out_degree(a), vertex_doesnt_exist);
    EXPECT_THROW(graph.get_in_degree(a), vertex_doesnt_exist);

}

TEST(TestHashTable, Clear){

    HashTable<int, int> table([](int key) -> size_t {return key;}, 16);

    table.add(1, 10);
    table.add(2, 20);
    table.add(17, 30);

    table.clear();

    EXPECT_EQ(table.get_count(), 0);
    EXPECT_EQ(table.get_capacity(), 16);
    EXPECT_EQ(table.get_keys().get_length(), 0);

    EXPECT_FALSE(table.contains_key(1));
    EXPECT_FALSE(table.contains_key(2));
    EXPECT_FALSE(table.contains_key(17));

    EXPECT_THROW(table.get(1), key_not_found);

}

TEST(TestHashTable, ClearEmptyTable){

    HashTable<int, int> table([](int key) -> size_t {return key;}, 16);

    table.clear();

    EXPECT_EQ(table.get_count(), 0);
    EXPECT_EQ(table.get_capacity(), 16);

}

TEST(TestHashTable, AddAfterClear){

    HashTable<int, int> table([](int key) -> size_t {return key;}, 16);

    table.add(1, 10);
    table.clear();

    table.add(1, 100);
    table.add(2, 200);

    EXPECT_EQ(table.get_count(), 2);
    EXPECT_EQ(table.get(1), 100);
    EXPECT_EQ(table.get(2), 200);

}

TEST(TestGraph, IsEmpty){

    Graph<size_t, int, int> graph;

    EXPECT_TRUE(graph.is_empty());

    size_t a = 0;
    graph.add_vertex(a, 10);

    EXPECT_FALSE(graph.is_empty());

    graph.remove_vertex(a);

    EXPECT_TRUE(graph.is_empty());

}

TEST(TestGraph, Clear){

    Graph<size_t, int, int> graph;

    size_t a = 0;
    graph.add_vertex(a, 10);
    size_t b = 1;
    graph.add_vertex(b, 20);

    graph.add_edge(a, b, 5);
    graph.add_edge(a, b, 10);
    graph.add_edge(b, a, 15);
    graph.add_edge(a, a, 20);

    graph.clear();

    EXPECT_TRUE(graph.is_empty());

    EXPECT_EQ(graph.get_vertex_count(), 0);
    EXPECT_EQ(graph.get_edge_count(), 0);

    EXPECT_EQ(graph.get_vertices().get_length(), 0);
    EXPECT_EQ(graph.get_edges().get_length(), 0);

    EXPECT_FALSE(graph.contains_vertex(a));
    EXPECT_FALSE(graph.contains_vertex(b));
    EXPECT_FALSE(graph.contains_edge(a, b));

    graph.clear();

    EXPECT_TRUE(graph.is_empty());
    EXPECT_EQ(graph.get_edge_count(), 0);

}

TEST(TestGraph, AddAfterClear){

    Graph<size_t, int, int> graph;

    size_t a = 0;
    graph.add_vertex(a, 10);
    size_t b = 1;
    graph.add_vertex(b, 20);

    graph.add_edge(a, b, 5);

    graph.clear();

    size_t c = 2;
    graph.add_vertex(c, 30);
    size_t d = 3;
    graph.add_vertex(d, 40);

    graph.add_edge(c, d, 100);

    EXPECT_FALSE(graph.is_empty());

    EXPECT_EQ(graph.get_vertex_count(), 2);
    EXPECT_EQ(graph.get_edge_count(), 1);

    EXPECT_EQ(graph.get_vertex(c), 30);
    EXPECT_EQ(graph.get_vertex(d), 40);

    EXPECT_TRUE(graph.contains_edge(c, d, 100));

    EXPECT_FALSE(graph.contains_vertex(a));
    EXPECT_FALSE(graph.contains_vertex(b));

}

TEST(TestTape, ReadLeftMarker){

    Tape tape;

    EXPECT_EQ(tape.read(), U'∂');

}

TEST(TestTape, WriteLeftMarker){

    Tape tape;

    EXPECT_NO_THROW(tape.write(U'∂'));

    EXPECT_EQ(tape.read(), U'∂');

}

TEST(TestTape, ReplaceLeftMarker){

    Tape tape;

    EXPECT_THROW(tape.write(U'1'), wrong_delta_action);
    EXPECT_THROW(tape.write(U'0'), wrong_delta_action);

    EXPECT_EQ(tape.read(), U'∂');

}

TEST(TestTape, DeleteLeftMarker){

    Tape tape;

    EXPECT_THROW(tape.write(U'λ'), wrong_delta_action);

    EXPECT_EQ(tape.read(), U'∂');

}

TEST(TestTape, InitialHeadPosition){

    Tape tape;

    EXPECT_EQ(tape.get_head_pos(), 0);

}

TEST(TestTape, MoveRight){

    Tape tape;

    tape.move_right();

    EXPECT_EQ(tape.get_head_pos(), 1);
    EXPECT_EQ(tape.read(), U'λ');

    tape.move_right();

    EXPECT_EQ(tape.get_head_pos(), 2);

}

TEST(TestTape, MoveLeft){

    Tape tape;

    tape.move_right();
    tape.move_right();

    tape.move_left();

    EXPECT_EQ(tape.get_head_pos(), 1);

    tape.move_left();

    EXPECT_EQ(tape.get_head_pos(), 0);
    EXPECT_EQ(tape.read(), U'∂');

}

TEST(TestTape, MoveLeftOutOfRange){

    Tape tape;

    EXPECT_THROW(tape.move_left(), index_out_of_range);

    EXPECT_EQ(tape.get_head_pos(), 0);
    EXPECT_EQ(tape.read(), U'∂');

}

TEST(TestTape, MoveBetweenCells){

    Tape tape;

    tape.move_right();
    tape.write(U'1');

    tape.move_right();
    tape.write(U'0');

    EXPECT_EQ(tape.get_head_pos(), 2);

    tape.move_left();

    EXPECT_EQ(tape.get_head_pos(), 1);
    EXPECT_EQ(tape.read(), U'1');

    tape.move_right();

    EXPECT_EQ(tape.get_head_pos(), 2);
    EXPECT_EQ(tape.read(), U'0');

}

TEST(TestTape, MoveRightSeveralTimes){

    Tape tape;

    for (size_t i = 0; i < 1000; ++i){

        tape.move_right();

    }

    EXPECT_EQ(tape.get_head_pos(), 1000);
    EXPECT_EQ(tape.read(), U'λ');

}

TEST(TestTape, Clear){

    Tape tape;

    tape.move_right();
    tape.write(U'1');

    tape.move_right();
    tape.write(U'0');

    tape.clear();

    EXPECT_EQ(tape.get_head_pos(), 0);
    EXPECT_EQ(tape.read(), U'∂');

    tape.move_right();

    EXPECT_EQ(tape.read(), U'λ');

    tape.move_right();

    EXPECT_EQ(tape.read(), U'λ');

}

TEST(TestTape, ClearEmptyTape){

    Tape tape;

    tape.clear();

    EXPECT_EQ(tape.get_head_pos(), 0);
    EXPECT_EQ(tape.read(), U'∂');

}

TEST(TestTape, WriteAfterClear){

    Tape tape;

    tape.move_right();
    tape.write(U'1');

    tape.clear();

    tape.move_right();
    tape.write(U'0');

    EXPECT_EQ(tape.get_head_pos(), 1);
    EXPECT_EQ(tape.read(), U'0');

    tape.move_left();

    EXPECT_EQ(tape.read(), U'∂');

}

TEST(TestTape, LoadWord){

    Tape tape;

    tape.load(U"101");

    EXPECT_EQ(tape.get_head_pos(), 0);
    EXPECT_EQ(tape.read(), U'∂');

    tape.move_right();
    EXPECT_EQ(tape.read(), U'1');

    tape.move_right();
    EXPECT_EQ(tape.read(), U'0');

    tape.move_right();
    EXPECT_EQ(tape.read(), U'1');

    tape.move_right();
    EXPECT_EQ(tape.read(), U'λ');

}

TEST(TestTape, LoadEmptyWord){

    Tape tape;

    tape.load(U"");

    EXPECT_EQ(tape.get_head_pos(), 0);
    EXPECT_EQ(tape.read(), U'∂');

    tape.move_right();

    EXPECT_EQ(tape.read(), U'λ');

}

TEST(TestTape, LoadWordWithBlankSymbols){

    Tape tape;

    tape.load(U"1λ0");

    tape.move_right();
    EXPECT_EQ(tape.read(), U'1');

    tape.move_right();
    EXPECT_EQ(tape.read(), U'λ');

    tape.move_right();
    EXPECT_EQ(tape.read(), U'0');

}

TEST(TestTape, LoadWordWithLeftMarker){

    Tape tape;

    tape.load(U"101");

    EXPECT_THROW(tape.load(U"1∂0"), wrong_delta_action);

    EXPECT_EQ(tape.get_head_pos(), 0);

    tape.move_right();
    EXPECT_EQ(tape.read(), U'1');

    tape.move_right();
    EXPECT_EQ(tape.read(), U'0');

    tape.move_right();
    EXPECT_EQ(tape.read(), U'1');

}

TEST(TestTape, ReloadWord){

    Tape tape;

    tape.load(U"101");

    tape.move_right();
    tape.move_right();

    tape.load(U"0");

    EXPECT_EQ(tape.get_head_pos(), 0);
    EXPECT_EQ(tape.read(), U'∂');

    tape.move_right();
    EXPECT_EQ(tape.read(), U'0');

    tape.move_right();
    EXPECT_EQ(tape.read(), U'λ');

    tape.move_right();
    EXPECT_EQ(tape.read(), U'λ');

}

TEST(TestTape, GetBlankSymbol){

    EXPECT_EQ(Tape::get_blank_symbol(), U'λ');

}

TEST(TestTape, GetLeftMarker){

    EXPECT_EQ(Tape::get_left_marker(), U'∂');

}

TEST(TestTuringMachine, AddState){

    TuringMachine tm;

    tm.add_state(State{"q0", false});
    tm.add_state(State{"q1", true});

    EXPECT_TRUE(tm.containes_state("q0"));
    EXPECT_TRUE(tm.containes_state("q1"));

    EXPECT_EQ(tm.get_states().get_length(), 2);

}

TEST(TestTuringMachine, AddStateWithSameName){

    TuringMachine tm;

    tm.add_state(State{"q0", false});

    EXPECT_THROW(tm.add_state(State("q0", false)), vertex_already_exists);
    EXPECT_THROW(tm.add_state(State("q0", true)), vertex_already_exists);

    EXPECT_EQ(tm.get_states().get_length(), 1);

}

TEST(TestTuringMachine, RemoveState){

    TuringMachine tm;

    tm.add_state(State{"q0", false});
    tm.add_state(State{"q1", true});

    tm.remove_state("q0");

    EXPECT_FALSE(tm.containes_state("q0"));
    EXPECT_TRUE(tm.containes_state("q1"));

    EXPECT_EQ(tm.get_states().get_length(), 1);

}

TEST(TestTuringMachine, RemoveMissingState){

    TuringMachine tm;

    tm.add_state(State{"q0", false});

    EXPECT_THROW(tm.remove_state("q1"), vertex_doesnt_exist);

    EXPECT_EQ(tm.get_states().get_length(), 1);
    EXPECT_TRUE(tm.containes_state("q0"));

}

TEST(TestTuringMachine, RemoveAllStates){

    TuringMachine tm;

    tm.add_state(State{"q0", false});
    tm.add_state(State{"q1", true});

    tm.remove_state("q0");
    tm.remove_state("q1");

    EXPECT_EQ(tm.get_states().get_length(), 0);

    EXPECT_FALSE(tm.containes_state("q0"));
    EXPECT_FALSE(tm.containes_state("q1"));

}

TEST(TestTuringMachine, AddStateAfterRemoval){

    TuringMachine tm;

    tm.add_state(State{"q0", false});
    tm.remove_state("q0");

    EXPECT_NO_THROW(tm.add_state(State("q0", true)));

    auto states = tm.get_states();

    ASSERT_EQ(states.get_length(), 1);

    EXPECT_EQ(states[0].name, "q0");
    EXPECT_TRUE(states[0].is_final);

}

TEST(TestTuringMachine, ContainesState){

    TuringMachine tm;

    EXPECT_FALSE(tm.containes_state("q0"));

    tm.add_state(State{"q0", false});

    EXPECT_TRUE(tm.containes_state("q0"));
    EXPECT_FALSE(tm.containes_state("q1"));

    tm.remove_state("q0");

    EXPECT_FALSE(tm.containes_state("q0"));

}

TEST(TestTuringMachine, GetStatesFromEmptyMachine){

    TuringMachine tm;

    EXPECT_EQ(tm.get_states().get_length(), 0);

}

TEST(TestTuringMachine, GetStates){

    TuringMachine tm;

    tm.add_state(State{"q0", false});
    tm.add_state(State{"q1", false});
    tm.add_state(State{"q2", true});

    auto states = tm.get_states();

    ASSERT_EQ(states.get_length(), 3);

    for (size_t i = 0; i < states.get_length(); ++i){

        EXPECT_TRUE(tm.containes_state(states[i].name));
        EXPECT_EQ(states[i].is_final, states[i].name == "q2");

        for (size_t j = 0; j < i; ++j){

            EXPECT_NE(states[i].name, states[j].name);

        }

    }

}

TEST(TestTuringMachine, GetStatesAfterRemoval){

    TuringMachine tm;

    tm.add_state(State{"q0", false});
    tm.add_state(State{"q1", true});

    tm.remove_state("q0");

    auto states = tm.get_states();

    ASSERT_EQ(states.get_length(), 1);

    EXPECT_EQ(states[0].name, "q1");
    EXPECT_TRUE(states[0].is_final);

}

TEST(TestTuringMachine, GetStatesCopy){

    TuringMachine tm;

    tm.add_state(State{"q0", false});

    auto states = tm.get_states();

    ASSERT_EQ(states.get_length(), 1);

    states[0].name = "q1";
    states[0].is_final = true;

    EXPECT_TRUE(tm.containes_state("q0"));
    EXPECT_FALSE(tm.containes_state("q1"));

    auto original_states = tm.get_states();

    ASSERT_EQ(original_states.get_length(), 1);

    EXPECT_EQ(original_states[0].name, "q0");
    EXPECT_FALSE(original_states[0].is_final);

}

TEST(TestTuringMachine, AddTransition){

    TuringMachine tm;

    tm.add_state(State{"q0", false});
    tm.add_state(State{"q1", true});

    Command cmd{U'0', U'1', Direction::R};

    tm.add_transition("q0", "q1", cmd);

    auto transitions = tm.get_transitions();

    ASSERT_EQ(transitions.get_length(), 1);

    EXPECT_EQ(std::get<0>(transitions[0]), "q0");
    EXPECT_EQ(std::get<1>(transitions[0]), "q1");
    EXPECT_EQ(std::get<2>(transitions[0]), cmd);

}

TEST(TestTuringMachine, AddTransitionWithMissingState){

    TuringMachine tm;

    tm.add_state(State{"q0", false});

    Command cmd{U'0', U'1', Direction::R};

    EXPECT_THROW(tm.add_transition("q0", "q1", cmd), vertex_doesnt_exist);
    EXPECT_THROW(tm.add_transition("q1", "q0", cmd), vertex_doesnt_exist);

    EXPECT_EQ(tm.get_transitions().get_length(), 0);

}

TEST(TestTuringMachine, RemoveTransition){

    TuringMachine tm;

    tm.add_state(State{"q0", false});
    tm.add_state(State{"q1", true});

    Command cmd{U'0', U'1', Direction::R};

    tm.add_transition("q0", "q1", cmd);
    tm.remove_transition("q0", "q1", cmd);

    EXPECT_EQ(tm.get_transitions().get_length(), 0);

    EXPECT_THROW(tm.remove_transition("q0", "q1", cmd), edge_doesnt_exist);

}

TEST(TestTuringMachine, SelfLoopTransition){

    TuringMachine tm;

    tm.add_state(State{"q0", false});

    Command cmd{U'0', U'1', Direction::R};

    tm.add_transition("q0", "q0", cmd);

    auto transitions = tm.get_transitions();

    ASSERT_EQ(transitions.get_length(), 1);

    EXPECT_EQ(std::get<0>(transitions[0]), "q0");
    EXPECT_EQ(std::get<1>(transitions[0]), "q0");
    EXPECT_EQ(std::get<2>(transitions[0]), cmd);

}

TEST(TestTuringMachine, RemoveStateWithTransitions){

    TuringMachine tm;

    tm.add_state(State{"q0", false});
    tm.add_state(State{"q1", false});
    tm.add_state(State{"q2", true});

    tm.add_transition("q0", "q1", Command{U'0', U'1', Direction::R});
    tm.add_transition("q1", "q2", Command{U'1', U'0', Direction::L});

    tm.remove_state("q1");

    EXPECT_EQ(tm.get_transitions().get_length(), 0);
    EXPECT_EQ(tm.get_states().get_length(), 2);

}

TEST(TestTuringMachine, GetTransitionsFromEmptyMachine){

    TuringMachine tm;

    EXPECT_EQ(tm.get_transitions().get_length(), 0);

}

TEST(TestTuringMachine, AddNondeterministicTransition){

    TuringMachine tm;

    tm.add_state(State{"q0", false});
    tm.add_state(State{"q1", false});
    tm.add_state(State{"q2", true});

    tm.add_transition("q0", "q1", Command{U'0', U'1', Direction::R});

    EXPECT_THROW(tm.add_transition("q0", "q2", Command(U'0', U'0', Direction::L)), not_determ_move);

    EXPECT_EQ(tm.get_transitions().get_length(), 1);

}

TEST(TestTuringMachine, AddIdenticalTransition){

    TuringMachine tm;

    tm.add_state(State{"q0", false});
    tm.add_state(State{"q1", true});

    Command cmd{U'0', U'1', Direction::R};

    tm.add_transition("q0", "q1", cmd);

    EXPECT_THROW(tm.add_transition("q0", "q1", cmd), not_determ_move);

    EXPECT_EQ(tm.get_transitions().get_length(), 1);

}

TEST(TestTuringMachine, TransitionsWithDifferentReadSymbols){

    TuringMachine tm;

    tm.add_state(State{"q0", false});
    tm.add_state(State{"q1", true});

    tm.add_transition("q0", "q1", Command{U'0', U'1', Direction::R});

    EXPECT_NO_THROW(tm.add_transition("q0", "q1", Command(U'1', U'0', Direction::L)));

    EXPECT_EQ(tm.get_transitions().get_length(), 2);

}

TEST(TestTuringMachine, SameReadSymbolFromDifferentStates){

    TuringMachine tm;

    tm.add_state(State{"q0", false});
    tm.add_state(State{"q1", false});
    tm.add_state(State{"q2", true});

    tm.add_transition("q0", "q2", Command{U'0', U'1', Direction::R});

    EXPECT_NO_THROW(tm.add_transition("q1", "q2", Command(U'0', U'1', Direction::R)));

    EXPECT_EQ(tm.get_transitions().get_length(), 2);

}

TEST(TestTuringMachine, StepWithoutStart){

    TuringMachine tm;

    EXPECT_THROW(tm.make_step(), machine_not_started);

}

TEST(TestTuringMachine, SetMissingStartState){

    TuringMachine tm;

    EXPECT_THROW(tm.set_start("q0"), vertex_doesnt_exist);

}

TEST(TestTuringMachine, StepFromFinalState){

    TuringMachine tm;

    tm.add_state(State{"q0", true});
    tm.add_state(State{"q1", false});

    tm.add_transition("q0", "q1", Command{U'∂', U'∂', Direction::R});

    tm.set_start("q0");

    EXPECT_FALSE(tm.make_step());

}

TEST(TestTuringMachine, StepWithoutSuitableTransition){

    TuringMachine tm;

    tm.add_state(State{"q0", false});
    tm.add_state(State{"q1", true});

    tm.add_transition("q0", "q1", Command{U'1', U'0', Direction::R});

    tm.load_word(U"1");
    tm.set_start("q0");

    EXPECT_FALSE(tm.make_step());

}

TEST(TestTuringMachine, MakeSteps){

    TuringMachine tm;

    tm.add_state(State{"q0", false});
    tm.add_state(State{"q1", false});
    tm.add_state(State{"q2", false});
    tm.add_state(State{"q3", false});
    tm.add_state(State{"q4", true});

    tm.add_transition("q0", "q1", Command{U'∂', U'∂', Direction::R});
    tm.add_transition("q1", "q2", Command{U'1', U'0', Direction::R});
    tm.add_transition("q2", "q3", Command{U'1', U'1', Direction::L});
    tm.add_transition("q3", "q4", Command{U'0', U'0', Direction::H});

    tm.load_word(U"11");
    tm.set_start("q0");

    EXPECT_TRUE(tm.make_step());
    EXPECT_TRUE(tm.make_step());
    EXPECT_TRUE(tm.make_step());
    EXPECT_TRUE(tm.make_step());

    EXPECT_FALSE(tm.make_step());

}

TEST(TestTuringMachine, LoadWordAfterStart){

    TuringMachine tm;

    tm.add_state(State{"q0", false});
    tm.add_state(State{"q1", true});

    tm.add_transition("q0", "q1", Command{U'∂', U'∂', Direction::R});

    tm.load_word(U"101");
    tm.set_start("q0");

    EXPECT_TRUE(tm.make_step());

    tm.load_word(U"010");

    EXPECT_THROW(tm.make_step(), machine_not_started);

    tm.set_start("q0");

    EXPECT_TRUE(tm.make_step());

}

TEST(TestTuringMachine, GetCurrentState){

    TuringMachine tm;

    EXPECT_FALSE(tm.get_curr_state().has_value());

    tm.add_state(State{"q0", false});
    tm.add_state(State{"q1", true});

    tm.add_transition("q0", "q1", Command{U'∂', U'∂', Direction::R});

    tm.set_start("q0");

    EXPECT_EQ(tm.get_curr_state(), "q0");

    EXPECT_TRUE(tm.make_step());

    EXPECT_EQ(tm.get_curr_state(), "q1");

}

TEST(TestTuringMachine, GetTape){

    TuringMachine tm;

    tm.add_state(State{"q0", false});
    tm.add_state(State{"q1", false});
    tm.add_state(State{"q2", true});

    tm.add_transition("q0", "q1", Command{U'∂', U'∂', Direction::R});
    tm.add_transition("q1", "q2", Command{U'1', U'0', Direction::H});

    tm.load_word(U"1");
    tm.set_start("q0");

    EXPECT_EQ(tm.get_tape().get_head_pos(), 0);
    EXPECT_EQ(tm.get_tape().read(), U'∂');

    EXPECT_TRUE(tm.make_step());

    EXPECT_EQ(tm.get_tape().get_head_pos(), 1);
    EXPECT_EQ(tm.get_tape().read(), U'1');

    EXPECT_TRUE(tm.make_step());

    EXPECT_EQ(tm.get_tape().get_head_pos(), 1);
    EXPECT_EQ(tm.get_tape().read(), U'0');

}

TEST(TestTuringMachine, Clear){

    TuringMachine tm;

    tm.add_state(State{"q0", false});
    tm.add_state(State{"q1", true});

    tm.add_transition("q0", "q1", Command{U'∂', U'∂', Direction::R});

    tm.load_word(U"101");
    tm.set_start("q0");
    tm.make_step();

    tm.clear();

    EXPECT_EQ(tm.get_states().get_length(), 0);
    EXPECT_EQ(tm.get_transitions().get_length(), 0);

    EXPECT_FALSE(tm.get_curr_state().has_value());

    EXPECT_EQ(tm.get_tape().get_head_pos(), 0);
    EXPECT_EQ(tm.get_tape().read(), U'∂');

    EXPECT_THROW(tm.make_step(), machine_not_started);

}

TEST(TestTuringMachine, RunUntilFinalState){

    TuringMachine tm;

    tm.add_state(State{"q0", false});
    tm.add_state(State{"q1", false});
    tm.add_state(State{"q2", true});

    tm.add_transition("q0", "q1", Command{U'∂', U'∂', Direction::R});
    tm.add_transition("q1", "q1", Command{U'1', U'0', Direction::R});
    tm.add_transition("q1", "q2", Command{U'λ', U'λ', Direction::L});

    tm.load_word(U"111");
    tm.set_start("q0");

    tm.run(100);

    EXPECT_EQ(tm.get_curr_state(), "q2");
    EXPECT_EQ(tm.get_tape().get_head_pos(), 3);
    EXPECT_EQ(tm.get_tape().read(), U'0');

    EXPECT_FALSE(tm.make_step());

}

TEST(TestTuringMachine, RunWithStepLimit){

    TuringMachine tm;

    tm.add_state(State{"q0", false});

    tm.add_transition("q0", "q0", Command{U'∂', U'∂', Direction::R});
    tm.add_transition("q0", "q0", Command{U'λ', U'1', Direction::R});

    tm.set_start("q0");

    tm.run(100);

    EXPECT_EQ(tm.get_curr_state(), "q0");
    EXPECT_EQ(tm.get_tape().get_head_pos(), 100);

    EXPECT_TRUE(tm.make_step());
    EXPECT_EQ(tm.get_tape().get_head_pos(), 101);

}

TEST(TestTuringMachine, RunWithoutStart){

    TuringMachine tm;

    EXPECT_THROW(tm.run(100), machine_not_started);

}

TEST(TestTuringMachine, RemoveCurrentState){

    TuringMachine tm;

    tm.add_state(State{"q0", false});
    tm.add_state(State{"q1", true});

    tm.set_start("q0");

    tm.remove_state("q1");

    EXPECT_EQ(tm.get_curr_state(), "q0");

    tm.remove_state("q0");

    EXPECT_FALSE(tm.get_curr_state().has_value());
    EXPECT_THROW(tm.make_step(), machine_not_started);

}

TEST(TestGraph, CreateFromDictionary){

    Graph<int, int, int> graph = Graph<int, int, int>::from_any_dict<HashTable>();

    EXPECT_TRUE(graph.is_empty());
    EXPECT_EQ(graph.get_vertex_count(), 0);
    EXPECT_EQ(graph.get_edge_count(), 0);

    graph.add_vertex(1, 10);
    graph.add_vertex(2, 20);

    graph.add_edge(1, 2, 100);

    EXPECT_EQ(graph.get_vertex_count(), 2);
    EXPECT_EQ(graph.get_edge_count(), 1);

    EXPECT_EQ(graph.get_vertex(1), 10);
    EXPECT_EQ(graph.get_vertex(2), 20);
    EXPECT_TRUE(graph.contains_edge(1, 2, 100));

}

TEST(TestGraphAlgorithms, DFS){

    Graph<int, int, int> graph;

    for (int i = 1; i <= 5; ++i){

        graph.add_vertex(i, i * 10);

    }

    graph.add_edge(1, 2, 100);
    graph.add_edge(1, 3, 100);
    graph.add_edge(2, 4, 100);
    graph.add_edge(2, 5, 100);

    auto res = GraphAlgorithms::dfs(graph, 1);

    ASSERT_EQ(res.get_length(), 5);

    EXPECT_EQ(res[0], 1);
    EXPECT_EQ(res[1], 2);
    EXPECT_EQ(res[2], 4);
    EXPECT_EQ(res[3], 5);
    EXPECT_EQ(res[4], 3);

}

TEST(TestGraphAlgorithms, DFSWithCycle){

    Graph<int, int, int> graph;

    graph.add_vertex(1, 10);
    graph.add_vertex(2, 20);
    graph.add_vertex(3, 30);

    graph.add_edge(1, 2, 100);
    graph.add_edge(2, 3, 100);
    graph.add_edge(3, 1, 100);

    auto res = GraphAlgorithms::dfs(graph, 1);

    ASSERT_EQ(res.get_length(), 3);

    EXPECT_EQ(res[0], 1);
    EXPECT_EQ(res[1], 2);
    EXPECT_EQ(res[2], 3);

}

TEST(TestGraphAlgorithms, IsAchievable){

    Graph<int, int, int> graph;

    graph.add_vertex(1, 10);
    graph.add_vertex(2, 20);
    graph.add_vertex(3, 30);
    graph.add_vertex(4, 40);

    graph.add_edge(1, 2, 100);
    graph.add_edge(2, 3, 100);

    EXPECT_TRUE(GraphAlgorithms::is_achievable(graph, 1, 2));
    EXPECT_TRUE(GraphAlgorithms::is_achievable(graph, 1, 3));
    EXPECT_TRUE(GraphAlgorithms::is_achievable(graph, 1, 1));

    EXPECT_FALSE(GraphAlgorithms::is_achievable(graph, 3, 1));
    EXPECT_FALSE(GraphAlgorithms::is_achievable(graph, 1, 4));

}

TEST(TestGraphConstructor, FromNotEmptyIdictionary){

    HashTable<int, int> table;

    table.add(10, 10);
    table.add(20, 20);
    table.add(30, 30);

    Graph<int, int, int> graph(table);

    EXPECT_EQ(graph.get_vertex_count(), 3);
    EXPECT_EQ(graph.get_edge_count(), 0);
    EXPECT_TRUE(graph.contains_vertex(10));
    EXPECT_TRUE(graph.contains_vertex(20));
    EXPECT_TRUE(graph.contains_vertex(30));

}