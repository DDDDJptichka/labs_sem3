#pragma once

#include "HashTable.hpp"

template <typename T, typename E> class Graph{

    private:

        struct Edge{

            size_t id_to;
            E value;

        };

        HashTable<size_t, T> vertices;
        HashTable<size_t, ArraySequence<Edge>> adjacency;
        size_t next_id = 0;
        size_t adjacency_count = 0;

    public:

        size_t add_vertex(const T& value){

            size_t id = ++next_id;

            vertices.add(id, value);
            adjacency.add(id, ArraySequence<Edge>());

            return id;

        }

        void add_edge(size_t from, size_t to, const E& value){

            

        }

};