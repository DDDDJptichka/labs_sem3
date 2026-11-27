#include <gtest/gtest.h>

#include "Includes/Tree.hpp"
#include "Includes/Exception.hpp"

TEST(TestTree, create_empty){

    Tree<int> tree;

    EXPECT_THROW(tree.get_root(), root_is_empty);

}

TEST(TestTree, create_with_val){

    Tree<int> tree(10);

    EXPECT_EQ(tree.get_root(), 10);
    EXPECT_TRUE(tree.find(10));

}

TEST(TestTree, add){

    Tree<int> tree;

    tree.add(10);
    tree.add(5);
    tree.add(15);
    tree.add(3);
    tree.add(7);

    EXPECT_EQ(tree.get_root(), 10);
    EXPECT_TRUE(tree.find(5));
    EXPECT_TRUE(tree.find(15));
    EXPECT_TRUE(tree.find(3));
    EXPECT_TRUE(tree.find(7));

}

TEST(TestTree, find){

    Tree<int> tree;

    tree.add(10);
    tree.add(5);
    tree.add(15);

    EXPECT_TRUE(tree.find(10));
    EXPECT_TRUE(tree.find(5));
    EXPECT_TRUE(tree.find(15));
    EXPECT_FALSE(tree.find(100));
    EXPECT_FALSE(tree.find(-5));

}

TEST(TestTree, remove_empty){

    Tree<int> tree;

    EXPECT_FALSE(tree.remove(10));

}

TEST(TestTree, remove_not_found){

    Tree<int> tree;

    tree.add(10);
    tree.add(5);
    tree.add(15);

    EXPECT_FALSE(tree.remove(100));
    EXPECT_TRUE(tree.find(10));
    EXPECT_TRUE(tree.find(5));
    EXPECT_TRUE(tree.find(15));

}

TEST(TestTree, remove_leaf){

    Tree<int> tree;

    tree.add(10);
    tree.add(5);
    tree.add(15);

    EXPECT_TRUE(tree.remove(5));

    EXPECT_FALSE(tree.find(5));
    EXPECT_TRUE(tree.find(10));
    EXPECT_TRUE(tree.find(15));

}

TEST(TestTree, remove_with_left_child){

    Tree<int> tree;

    tree.add(10);
    tree.add(5);
    tree.add(3);

    EXPECT_TRUE(tree.remove(5));

    EXPECT_FALSE(tree.find(5));
    EXPECT_TRUE(tree.find(3));
    EXPECT_TRUE(tree.find(10));

    EXPECT_TRUE(tree.remove(3));
    EXPECT_FALSE(tree.find(3));

}

TEST(TestTree, remove_with_right_child){

    Tree<int> tree;

    tree.add(10);
    tree.add(15);
    tree.add(20);

    EXPECT_TRUE(tree.remove(15));

    EXPECT_FALSE(tree.find(15));
    EXPECT_TRUE(tree.find(20));
    EXPECT_TRUE(tree.find(10));

    EXPECT_TRUE(tree.remove(20));
    EXPECT_FALSE(tree.find(20));

}

TEST(TestTree, remove_with_two_children){

    Tree<int> tree;

    tree.add(20);
    tree.add(10);
    tree.add(30);
    tree.add(5);
    tree.add(15);
    tree.add(12);
    tree.add(17);

    EXPECT_TRUE(tree.remove(10));
    EXPECT_FALSE(tree.find(10));

    EXPECT_TRUE(tree.find(20));
    EXPECT_TRUE(tree.find(30));
    EXPECT_TRUE(tree.find(5));
    EXPECT_TRUE(tree.find(15));
    EXPECT_TRUE(tree.find(12));
    EXPECT_TRUE(tree.find(17));

}

TEST(TestTree, remove_single_root){

    Tree<int> tree(10);

    EXPECT_TRUE(tree.remove(10));

    EXPECT_FALSE(tree.find(10));
    EXPECT_THROW(tree.get_root(), root_is_empty);

}

TEST(TestTree, remove_root_with_one_child){

    Tree<int> tree;

    tree.add(10);
    tree.add(5);

    EXPECT_TRUE(tree.remove(10));

    EXPECT_EQ(tree.get_root(), 5);
    EXPECT_FALSE(tree.find(10));
    EXPECT_TRUE(tree.find(5));

}

TEST(TestTree, remove_root_with_two_children){

    Tree<int> tree;

    tree.add(10);
    tree.add(5);
    tree.add(15);
    tree.add(3);
    tree.add(8);

    EXPECT_TRUE(tree.remove(10));

    EXPECT_EQ(tree.get_root(), 8);
    EXPECT_FALSE(tree.find(10));
    EXPECT_TRUE(tree.find(5));
    EXPECT_TRUE(tree.find(15));
    EXPECT_TRUE(tree.find(3));
    EXPECT_TRUE(tree.find(8));

}

TEST(TestTree, duplicates){

    Tree<int> tree;

    tree.add(10);
    tree.add(5);
    tree.add(5);
    tree.add(5);

    EXPECT_TRUE(tree.remove(5));
    EXPECT_TRUE(tree.find(5));

    EXPECT_TRUE(tree.remove(5));
    EXPECT_TRUE(tree.find(5));

    EXPECT_TRUE(tree.remove(5));
    EXPECT_FALSE(tree.find(5));

    EXPECT_FALSE(tree.remove(5));
    EXPECT_TRUE(tree.find(10));

}

TEST(TestTree, remove_all){

    Tree<int> tree;

    tree.add(10);
    tree.add(5);
    tree.add(15);
    tree.add(3);
    tree.add(7);

    EXPECT_TRUE(tree.remove(10));
    EXPECT_TRUE(tree.remove(5));
    EXPECT_TRUE(tree.remove(15));
    EXPECT_TRUE(tree.remove(3));
    EXPECT_TRUE(tree.remove(7));

    EXPECT_FALSE(tree.find(10));
    EXPECT_FALSE(tree.find(5));
    EXPECT_FALSE(tree.find(15));
    EXPECT_FALSE(tree.find(3));
    EXPECT_FALSE(tree.find(7));

    EXPECT_THROW(tree.get_root(), root_is_empty);

}

TEST(TestTree, string){

    Tree<std::string> tree;

    tree.add("banana");
    tree.add("apple");
    tree.add("cccccc");

    EXPECT_TRUE(tree.find("banana"));
    EXPECT_TRUE(tree.find("apple"));
    EXPECT_TRUE(tree.find("cccccc"));

    EXPECT_FALSE(tree.find("brbrbr"));

    EXPECT_TRUE(tree.remove("apple"));
    EXPECT_FALSE(tree.find("apple"));

}

TEST(TestTree, map){

    Tree<int> tree;

    tree.add(10);
    tree.add(5);
    tree.add(15);

    Tree<int> res = tree.map<int>([](int x){return x + 2;});

    EXPECT_TRUE(res.find(12));
    EXPECT_TRUE(res.find(7));
    EXPECT_TRUE(res.find(17));
    EXPECT_EQ(res.get_root(), 12);

}

TEST(TestTree, map_empty){

    Tree<int> tree;
    Tree<int> res = tree.map<int>([](int x){return x + 10;});

    EXPECT_THROW(res.get_root(), root_is_empty);

}

TEST(TestTree, where){

    Tree<int> tree;

    tree.add(10);
    tree.add(5);
    tree.add(15);
    tree.add(3);
    tree.add(20);

    Tree<int> res = tree.where([](int x){return x > 10;});

    EXPECT_TRUE(res.find(15));
    EXPECT_TRUE(res.find(20));

    EXPECT_FALSE(res.find(10));
    EXPECT_FALSE(res.find(5));
    EXPECT_FALSE(res.find(3));

    EXPECT_EQ(tree.get_root(), 10);
    EXPECT_EQ(res.get_root(), 15);

}

TEST(TestTree, where_empty){

    Tree<int> tree;
    Tree<int> res = tree.where([](int x){return x > 10;});

    EXPECT_THROW(res.get_root(), root_is_empty);

}

TEST(TestTree, where_no_matches){

    Tree<int> tree;

    tree.add(10);
    tree.add(5);
    tree.add(15);

    Tree<int> res = tree.where([](int x){return x > 100;});

    EXPECT_THROW(res.get_root(), root_is_empty);

}

TEST(TestTree, reduce_sum){

    Tree<int> tree;

    tree.add(10);
    tree.add(5);
    tree.add(15);

    int res = tree.reduce<int>(0, [](int a, int b){return a + b;});

    EXPECT_EQ(res, 30);

}

TEST(TestTree, reduce_mult){

    Tree<int> tree;

    tree.add(2);
    tree.add(3);
    tree.add(4);

    int res = tree.reduce<int>(1, [](int a, int b){return a * b;});

    EXPECT_EQ(res, 24);

}

TEST(TestTree, reduce_empty){

    Tree<int> tree;

    int res = tree.reduce<int>(1, [](int a, int b){return a + b;});

    EXPECT_EQ(res, 1);

}

TEST(TestTree, reduce_2){

    Tree<int> tree;

    tree.add(5);
    tree.add(3);
    tree.add(7);

    int res = tree.reduce<int>(0, [](int a, int b){return a * 10 + b;});

    EXPECT_EQ(res, 537);

}

TEST(TestTree, reduce_different_type){

    Tree<int> tree;

    tree.add(10);
    tree.add(20);
    tree.add(30);

    std::string res = tree.reduce<std::string>(std::string(""), [](const std::string& a, int b){

        return a + std::to_string(b) + " ";

    });

    EXPECT_EQ(res, "20 10 30 ");

}

TEST(TestTree, get_subtree){

    Tree<int> tree;

    tree.add(10);
    tree.add(5);
    tree.add(15);
    tree.add(3);
    tree.add(20);

    Tree<int> res = tree.get_subtree(5);

    EXPECT_TRUE(res.find(5));
    EXPECT_TRUE(res.find(3));
    EXPECT_EQ(res.get_root(), 5);

    EXPECT_EQ(tree.get_root(), 10);

}

TEST(TestTree, get_subtree_1){

    Tree<int> tree;

    tree.add(10);
    tree.add(5);
    tree.add(15);
    tree.add(3);
    tree.add(20);

    Tree<int> res = tree.get_subtree(3);

    EXPECT_TRUE(res.find(3));
    EXPECT_EQ(res.get_root(), 3);
    
    EXPECT_EQ(tree.get_root(), 10);

}

TEST(TestTree, get_subtree_empty){

    Tree<int> tree;

    tree.add(10);
    tree.add(5);
    tree.add(15);
    tree.add(3);
    tree.add(20);

    Tree<int> res = tree.get_subtree(300);

    EXPECT_THROW(res.get_root(), root_is_empty);
    
    EXPECT_EQ(tree.get_root(), 10);

}

TEST(TestTree, get_subtree_tree){

    Tree<int> tree;

    tree.add(10);
    tree.add(5);
    tree.add(15);
    tree.add(3);
    tree.add(20);

    Tree<int> res = tree.get_subtree(10);

    EXPECT_EQ(res.to_string(), "10 5 3 15 20 ");
    EXPECT_EQ(tree.get_root(), 10);

}

TEST(TestTree, to_string_empty){

    Tree<int> tree;

    EXPECT_EQ(tree.to_string(), "");

}

TEST(TestTree, to_string_single){

    Tree<int> tree(10);

    EXPECT_EQ(tree.to_string(), "10 ");

}

TEST(TestTree, to_string){

    Tree<int> tree;

    tree.add(10);
    tree.add(5);
    tree.add(15);
    tree.add(3);
    tree.add(7);
    tree.add(20);

    EXPECT_EQ(tree.to_string(), "10 5 3 7 15 20 ");

}

TEST(TestTree, to_string_no_change){

    Tree<int> tree;

    tree.add(10);
    tree.add(5);
    tree.add(15);

    std::string res = tree.to_string();

    EXPECT_EQ(res, "10 5 15 ");

    EXPECT_EQ(tree.get_root(), 10);
    EXPECT_TRUE(tree.find(5));
    EXPECT_TRUE(tree.find(15));

}

TEST(TestTree, to_string_duplicates){

    Tree<int> tree;

    tree.add(10);
    tree.add(5);
    tree.add(5);
    tree.add(15);
    tree.add(10);

    EXPECT_EQ(tree.to_string(), "10 10 5 5 15 ");

}

TEST(TestTree, to_string_negative){

    Tree<int> tree;

    tree.add(0);
    tree.add(-10);
    tree.add(10);
    tree.add(-20);
    tree.add(-5);

    EXPECT_EQ(tree.to_string(), "0 -10 -20 -5 10 ");

}

TEST(TestTree, to_string_strings){

    Tree<std::string> tree;

    tree.add("banana");
    tree.add("apple");
    tree.add("cherry");

    EXPECT_EQ(tree.to_string(), "banana apple cherry ");

}

TEST(TestTree, to_string_after_remove){

    Tree<int> tree;

    tree.add(10);
    tree.add(5);
    tree.add(15);
    tree.add(3);
    tree.add(7);

    EXPECT_TRUE(tree.remove(5));

    EXPECT_EQ(tree.to_string(), "10 3 7 15 ");
    EXPECT_TRUE(tree.find(3));
    EXPECT_TRUE(tree.find(7));

}

TEST(TestTree, from_string){

    Tree<int> tree = Tree<int>::from_string("10 5 3 7 15 20 ");

    EXPECT_EQ(tree.get_root(), 10);
    EXPECT_TRUE(tree.find(5));
    EXPECT_TRUE(tree.find(3));
    EXPECT_TRUE(tree.find(7));
    EXPECT_TRUE(tree.find(15));
    EXPECT_TRUE(tree.find(20));

    EXPECT_EQ(tree.to_string(), "10 5 3 7 15 20 ");

}

TEST(TestTree, from_string_empty){

    Tree<int> tree = Tree<int>::from_string("");

    EXPECT_THROW(tree.get_root(), root_is_empty);

}

TEST(TestTree, from_string_invalid){

    EXPECT_THROW(Tree<int>::from_string("10 5 abc 15"), invalid_str);

}

TEST(TestTree, from_string_avl){

    Tree<int> tree;

    tree.add(10);
    tree.add(5);
    tree.add(15);
    tree.add(3);
    tree.add(7);

    Tree<int> res = Tree<int>::from_string(tree.to_string());

    EXPECT_EQ(res.to_string(), "5 3 10 7 15 ");

}

TEST(TestTree, is_subtree_empty_tree_1){

    Tree<int> tree;
    Tree<int> subtree;

    EXPECT_TRUE(tree.is_subtree(subtree));

}

TEST(TestTree, is_subtree_empty_tree_2){

    Tree<int> tree;
    Tree<int> subtree(10);

    EXPECT_FALSE(tree.is_subtree(subtree));

}

TEST(TestTree, is_subtree_empty_tree_3){

    Tree<int> tree(10);
    Tree<int> subtree;

    EXPECT_TRUE(tree.is_subtree(subtree));

}

TEST(TestTree, is_subtree_tree){

    Tree<int> tree;

    tree.add(10);
    tree.add(5);
    tree.add(15);
    tree.add(3);
    tree.add(7);

    EXPECT_TRUE(tree.is_subtree(tree));

}

TEST(TestTree, is_subtree_1){

    Tree<int> tree;
    Tree<int> subtree;

    tree.add(10);
    tree.add(5);
    tree.add(15);
    tree.add(3);
    tree.add(7);

    subtree.add(5);
    subtree.add(3);
    subtree.add(7);

    EXPECT_TRUE(tree.is_subtree(subtree));

}

TEST(TestTree, is_subtree_same){

    Tree<int> tree;
    Tree<int> subtree;

    tree.add(10);
    tree.add(5);
    tree.add(15);
    tree.add(3);
    tree.add(7);

    subtree.add(10);
    subtree.add(5);
    subtree.add(15);
    subtree.add(3);
    subtree.add(7);

    EXPECT_TRUE(tree.is_subtree(subtree));

}

TEST(TestTree, is_subtree_false){

    Tree<int> tree;
    Tree<int> subtree;

    tree.add(10);
    tree.add(5);
    tree.add(15);
    tree.add(3);
    tree.add(7);

    subtree.add(10);
    subtree.add(50);
    subtree.add(150);
    subtree.add(3);
    subtree.add(7);

    EXPECT_FALSE(tree.is_subtree(subtree));

}

TEST(TestTree, is_subtree_single){

    Tree<int> tree;
    Tree<int> subtree;

    tree.add(10);
    tree.add(5);
    tree.add(15);
    tree.add(3);
    tree.add(7);

    subtree.add(7);

    EXPECT_TRUE(tree.is_subtree(subtree));

}

TEST(TestTree, is_subtree_not_leaf){

    Tree<int> tree;
    Tree<int> subtree;

    tree.add(10);
    tree.add(5);
    tree.add(15);
    tree.add(3);
    tree.add(7);

    subtree.add(5);

    EXPECT_FALSE(tree.is_subtree(subtree));

}

TEST(TestTree, is_subtree_3){

    Tree<int> tree;
    Tree<int> subtree;

    tree.add(10);
    tree.add(5);
    tree.add(5);
    tree.add(15);
    tree.add(3);
    tree.add(7);

    subtree.add(5);
    subtree.add(5);
    subtree.add(3);
    subtree.add(7);

    EXPECT_TRUE(tree.is_subtree(subtree));

}

TEST(TestTree, is_subtree_4){

    Tree<int> tree;
    Tree<int> subtree;

    tree.add(10);
    tree.add(5);
    tree.add(5);
    tree.add(15);
    tree.add(3);
    tree.add(7);

    subtree.add(5);
    subtree.add(3);
    subtree.add(7);

    EXPECT_FALSE(tree.is_subtree(subtree));

}

TEST(TestTree, avl_insert_LL){

    Tree<int> tree;

    tree.add(30);
    tree.add(20);
    tree.add(10);

    EXPECT_EQ(tree.to_string(), "20 10 30 ");

}

TEST(TestTree, avl_insert_RR){

    Tree<int> tree;

    tree.add(10);
    tree.add(20);
    tree.add(30);

    EXPECT_EQ(tree.to_string(), "20 10 30 ");

}

TEST(TestTree, avl_insert_LR){

    Tree<int> tree;

    tree.add(30);
    tree.add(10);
    tree.add(20);

    EXPECT_EQ(tree.to_string(), "20 10 30 ");

}

TEST(TestTree, avl_insert_RL){

    Tree<int> tree;

    tree.add(10);
    tree.add(30);
    tree.add(20);

    EXPECT_EQ(tree.to_string(), "20 10 30 ");

}

TEST(TestTree, avl_remove_LL){

    Tree<int> tree;

    tree.add(30);
    tree.add(20);
    tree.add(40);
    tree.add(10);
    tree.add(25);

    EXPECT_TRUE(tree.remove(40));
    EXPECT_EQ(tree.to_string(), "20 10 30 25 ");

}

TEST(TestTree, avl_remove_RR){

    Tree<int> tree;

    tree.add(20);
    tree.add(10);
    tree.add(30);
    tree.add(25);
    tree.add(40);

    EXPECT_TRUE(tree.remove(10));
    EXPECT_EQ(tree.to_string(), "30 20 25 40 ");

}

TEST(TestTree, avl_remove_LR){

    Tree<int> tree;

    tree.add(30);
    tree.add(20);
    tree.add(40);
    tree.add(25);

    EXPECT_TRUE(tree.remove(40));
    EXPECT_EQ(tree.to_string(), "25 20 30 ");

}

TEST(TestTree, avl_remove_RL){

    Tree<int> tree;

    tree.add(20);
    tree.add(10);
    tree.add(30);
    tree.add(25);

    EXPECT_TRUE(tree.remove(10));
    EXPECT_EQ(tree.to_string(), "25 20 30 ");

}

TEST(TestTree, avl_remove_duplicate_predecessor){

    Tree<int> tree;

    tree.add(20);
    tree.add(10);
    tree.add(30);
    tree.add(5);
    tree.add(15);
    tree.add(25);
    tree.add(35);
    tree.add(15);
    tree.add(15);

    EXPECT_TRUE(tree.remove(20));
    EXPECT_EQ(tree.to_string(), "15 15 15 10 5 30 25 35 ");

    EXPECT_TRUE(tree.remove(15));
    EXPECT_TRUE(tree.remove(15));
    EXPECT_EQ(tree.to_string(), "15 10 5 30 25 35 ");

    EXPECT_TRUE(tree.remove(15));
    EXPECT_EQ(tree.to_string(), "10 5 30 25 35 ");

}

TEST(TestTree, copy_constructor){

    Tree<int> a;

    for (int x : {10, 5, 15, 5}){

        a.add(x);
    
    }

    Tree<int> b(a);

    EXPECT_EQ(a.to_string(), b.to_string());
    EXPECT_EQ(b.get_count(), 4);

    b.remove(5);

    EXPECT_EQ(a.to_string(), "10 5 5 15 ");
    EXPECT_EQ(b.to_string(), "10 5 15 ");

}

TEST(TestTree, move_constructor){

    Tree<int> a(10);
    a.add(5);
    a.add(15);

    Tree<int> b(std::move(a));

    EXPECT_TRUE(a.is_empty());
    EXPECT_EQ(a.get_count(), 0);

    EXPECT_EQ(b.to_string(), "10 5 15 ");
    EXPECT_EQ(b.get_count(), 3);

}

TEST(TestTree, copy_assignment){

    Tree<int> a(10);
    a.add(5);

    Tree<int> b(100);

    b = a;

    EXPECT_EQ(b.to_string(), "10 5 ");
    EXPECT_EQ(b.get_count(), 2);

    b.add(20);

    EXPECT_EQ(a.to_string(), "10 5 ");

}

TEST(TestTree, move_assignment){

    Tree<int> a(10);
    a.add(5);

    Tree<int> b(100);
    b = std::move(a);

    EXPECT_TRUE(a.is_empty());
    EXPECT_EQ(a.get_count(), 0);

    EXPECT_EQ(b.to_string(), "10 5 ");
    EXPECT_EQ(b.get_count(), 2);

}


TEST(TestTree, self_assignment){

    Tree<int> tree(10);

    tree.add(5);
    tree.add(15);

    tree = tree;

    EXPECT_EQ(tree.to_string(), "10 5 15 ");
    EXPECT_EQ(tree.get_count(), 3);

}

TEST(TestTree, custom_comparator){

    Tree<int, std::greater<int>> tree;

    tree.add(10);
    tree.add(20);
    tree.add(5);

    EXPECT_EQ(tree.get_root(), 10);
    EXPECT_EQ(tree.to_string(), "10 20 5 ");

    EXPECT_TRUE(tree.find(20));
    EXPECT_TRUE(tree.find(5));

}

TEST(TestTree, custom_comparator_avl){

    Tree<int, std::greater<int>> tree;

    tree.add(10);
    tree.add(20);
    tree.add(30);

    EXPECT_EQ(tree.get_root(), 20);
    EXPECT_EQ(tree.to_string(), "20 30 10 ");

}

TEST(TestTree, custom_comparator_remove){

    Tree<int, std::greater<int>> tree;

    tree.add(20);
    tree.add(30);
    tree.add(10);

    EXPECT_TRUE(tree.remove(20));
    EXPECT_FALSE(tree.find(20));
    EXPECT_TRUE(tree.find(30));
    EXPECT_TRUE(tree.find(10));
    EXPECT_EQ(tree.get_count(), 2);

}

TEST(TestTree, custom_comparator_map){

    Tree<int, std::greater<>> tree;

    tree.add(10);
    tree.add(20);
    tree.add(5);

    auto res = tree.map<double>([](int x){return x / 2.0;});

    EXPECT_EQ(res.to_string(), "5 10 2.5 ");
    EXPECT_EQ(tree.to_string(), "10 20 5 ");

}

TEST(TestTree, custom2_comparator_avl){

    struct ABSCompare{

        bool operator()(const int& a, const int& b) const{

            return std::abs(a) < std::abs(b);

        }

    };

    Tree<int, ABSCompare> tree;

    tree.add(-10);
    tree.add(20);
    tree.add(-30);

    EXPECT_EQ(tree.get_root(), 20);
    EXPECT_EQ(tree.to_string(), "20 -10 -30 ");

}