#pragma once

#include "Graph.hpp"
#include "HashTable.hpp"

class GraphAlgorithms{

    private:

        template <typename Id, typename T, typename E> static void dfs_internal(const Graph<Id, T, E>& g, const Id& id, HashTable<Id, bool>& visited,
             ArraySequence<Id>& res){

                visited.add(id, true);
                res.append(id);

                ArraySequence<std::tuple<Id, Id, E>> edges = g.get_edges(id);
                size_t edges_count = edges.get_length();

                for (size_t i = 0; i < edges_count; ++i){

                    Id next = std::get<1>(edges[i]);

                    if (!visited.contains_key(next)){

                        dfs_internal(g, next, visited, res);

                    }

                }

        }

    public:

        template <typename Id, typename T, typename E> ArraySequence<Id> static dfs(const Graph<Id, T, E>& g, const Id& start){

            ArraySequence<Id> res;
            HashTable<Id, bool> visited;

            dfs_internal(g, start, visited, res);

            return res;

        }
        
        template <typename Id, typename T, typename E> static bool is_achievable(const Graph<Id, T, E>& g, const Id& from, const Id& to){

            ArraySequence<Id> achievable_from = dfs(g, from);
            size_t achievable_from_count = achievable_from.get_length();

            for(size_t i = 0; i < achievable_from_count; ++i){

                if (achievable_from[i] == to){

                    return true;

                }

            }

            return false;

        }

};