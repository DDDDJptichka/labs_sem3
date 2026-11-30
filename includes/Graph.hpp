#pragma once

#include <concepts>
#include <optional>

#include "HashTable.hpp"

template <typename T, typename E> class Graph{

    private:

        struct Edge{

            size_t id_to;
            E value;

        };

        static size_t graph_hash(const size_t id){

            return id;

        }

        HashTable<size_t, T> vertices;//todo IDictionary
        HashTable<size_t, ArraySequence<Edge>> adjacency;
        size_t next_id = 0;//todo alias на long long int
        size_t adjacency_count = 0;

        //структуры грани, ребра, в грани хранится указатель на начальную, конечную + значение//
        //сама структура вершины, вней сиквенс входящих рёбер, сиквенс исход//


    public:

        Graph(size_t bucket_count = 128) : vertices(graph_hash, bucket_count), adjacency(graph_hash, bucket_count){}

        size_t add_vertex(const T& value){

            size_t id = next_id++;

            vertices.add(id, value);
            adjacency.add(id, ArraySequence<Edge>());

            return id;

        }

        void add_edge(size_t id_from, size_t id_to, const E& value){

            if (!(vertices.contains_key(id_from) && vertices.contains_key(id_to))){

                throw vertex_doesnt_exist("One of the vertices doesn`t exist");

            }

            adjacency[id_from].append(Edge(id_to, value));
            ++adjacency_count;

        }

        void remove_vertex(size_t id){

            if (!vertices.contains_key(id)){

                throw vertex_doesnt_exist("One of the vertices doesn`t exist");

            }

            if (adjacency.contains_key(id)){

                adjacency_count -= adjacency[id].get_length();
                adjacency.remove(id);

            }

            for (size_t i = 0; i < next_id; ++i){

                if (adjacency.contains_key(i)){

                    ArraySequence<Edge>& i_edges = adjacency[i];

                    for (int j = 0; j < i_edges.get_length(); ++j){

                        if (i_edges[j].id_to == id){

                            i_edges.remove_at(j);
                            --adjacency_count;
                            --j;

                        }

                    }

                }

            }

            vertices.remove(id);

        }

        void remove_edge(size_t id_from, size_t id_to, const E& value){

            if (!(vertices.contains_key(id_from) && vertices.contains_key(id_to))){

                throw vertex_doesnt_exist("One of the vertices doesn`t exist");

            }

            if (!adjacency.contains_key(id_from)){

                throw edge_doesnt_exist("Edge doesn`t exist");

            }

            ArraySequence<Edge>& from_edges = adjacency[id_from];
            size_t from_edges_count = from_edges.get_length();

            for (size_t i = 0; i < from_edges_count; ++i){

                if ((from_edges[i].id_to == id_to) && (from_edges[i].value == value)){

                    from_edges.remove_at(i);
                    --adjacency_count;
                    return;

                }

            }

            throw edge_doesnt_exist("Edge doesn`t exist");

        }

        size_t get_vertex_count() const{

            return vertices.get_count();

        }

        size_t get_edge_count() const{

            return adjacency_count;

        }

        bool contains_vertex(const size_t id) const{

            return vertices.contains_key(id);

        }

        bool contains_edge(const size_t id_from, const size_t id_to, const std::optional<E>& value = std::nullopt) const{

            if (!(contains_vertex(id_from) && contains_vertex(id_to))){

                return false;

            }

            const ArraySequence<Edge>& from_edges = adjacency[id_from];
            size_t from_edges_len = from_edges.get_length();

            for (size_t i = 0; i < from_edges_len; ++i){

                if (from_edges[i].id_to == id_to){

                    if (!(value.has_value()) || (from_edges[i].value == value.value())){

                        return true;

                    }

                }

            }

            return false;

        }

        T get_vertex(size_t id) const{

            if (!(contains_vertex(id))){

                throw vertex_doesnt_exist("One of the vertices doesn`t exist");

            }

            return vertices.get(id);

        }

        void set_vertex(size_t id, const T& value){

            if (!(contains_vertex(id))){

                throw vertex_doesnt_exist("One of the vertices doesn`t exist");

            }

            vertices[id] = value;

        }

        ArraySequence<std::pair<size_t, T>> get_vertices() const{

            ArraySequence<std::pair<size_t, T>> vrt_values;
            ArraySequence<size_t> vrt_keys = vertices.get_keys();

            size_t vrt_keys_count = get_vertex_count();

            for (size_t i = 0; i < vrt_keys_count; ++i){

                vrt_values.append(std::make_pair(vrt_keys[i], vertices[vrt_keys[i]]));

            }

            return vrt_values;

        }

        ArraySequence<std::tuple<size_t, size_t, E>> get_edges(std::optional<size_t> id_from = std::nullopt, 
            std::optional<size_t> id_to = std::nullopt) const{

            if (!((!id_from.has_value() || (contains_vertex(id_from.value()))) && (!id_to.has_value() || contains_vertex(id_to.value())))){

                throw vertex_doesnt_exist("One of the vertices doesn`t exist");

            }

            ArraySequence<std::tuple<size_t, size_t, E>> edges;
            ArraySequence<size_t> ids_from;

            if (id_from.has_value()){

                ids_from.append(id_from.value());

            }
            else{

                ids_from = vertices.get_keys();

            }

            size_t ids_from_len = ids_from.get_length();

            for (size_t i = 0; i < ids_from_len; ++i){

                const ArraySequence<Edge>& from_edges = adjacency[ids_from[i]];
                size_t from_edges_len = from_edges.get_length();

                for (size_t j = 0; j < from_edges_len; ++j){

                    if (!id_to.has_value() || (from_edges[j].id_to == id_to.value())){

                        edges.append(std::make_tuple(ids_from[i] ,from_edges[j].id_to, from_edges[j].value));

                    }

                }
        
        }

            return edges;

        }

        void set_edge(size_t id_from, size_t id_to, const E& old_value, const E& new_value){

            if (!(contains_vertex(id_from) && contains_vertex(id_to))){

                throw vertex_doesnt_exist("One of the vertices doesn`t exist");

            }

            ArraySequence<Edge>& from_edges = adjacency[id_from];
            size_t from_edges_len = from_edges.get_length();

            for (size_t i = 0; i < from_edges_len; ++i){

                if ((from_edges[i].id_to == id_to) && (from_edges[i].value == old_value)){

                    from_edges[i].value = new_value;
                    
                    return;

                }

            }

            throw edge_doesnt_exist("Edge doesn`t exist");

        }

        size_t get_out_degree(size_t id) const{

            if (!(contains_vertex(id))){

                throw vertex_doesnt_exist("Vertex doesn`t exist");

            }

            return adjacency[id].get_length();

        }

        size_t get_in_degree(size_t id) const{

            if (!(contains_vertex(id))){

                throw vertex_doesnt_exist("Vertex doesn`t exist");

            }

            ArraySequence<size_t> ids_from = vertices.get_keys(); 
            size_t ids_from_len = ids_from.get_length();
            size_t inc_count = 0;

            for (size_t i = 0; i < ids_from_len; ++i){

                const ArraySequence<Edge>& from_edges = adjacency[ids_from[i]];
                size_t from_edges_len = from_edges.get_length();

                for (size_t j = 0; j < from_edges_len; ++j){

                    if (from_edges[j].id_to == id){

                        ++inc_count;

                    }

                }

            }

            return inc_count;

        }

        bool is_empty() const{

            return (vertices.get_count() == 0);

        }

        void clear(){

            vertices.clear();
            adjacency.clear();
            adjacency_count = 0;

        }

};