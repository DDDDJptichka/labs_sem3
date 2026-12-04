#pragma once

#include <optional>
#include <memory>
#include <tuple>

#include "IDictionary.hpp"  
#include "HashTable.hpp"

template <typename Id, typename T, typename E> class Graph{

    private:

        struct Edge;
        struct Vertex;

        using VertexPtr = std::shared_ptr<Vertex>;
        using EdgePtr = std::shared_ptr<Edge>;
        using WeakVertexPtr = std::weak_ptr<Vertex>;

        struct Edge{

            WeakVertexPtr from;
            WeakVertexPtr to;
            E value;

        };

        struct Vertex{

            Id id;
            T value;
            ArraySequence<EdgePtr> incoming_edges;
            ArraySequence<EdgePtr> outgoing_edges;

        };

        std::unique_ptr<IDictionary<Id, VertexPtr>> vertices;
        size_t adjacency_count = 0;

        Graph(std::unique_ptr<IDictionary<Id, VertexPtr>> verts) : vertices(std::move(verts)){}

    public:

        Graph() : Graph(std::make_unique<HashTable<Id, VertexPtr>>()){}

        template <template <typename Key, typename Value> class Dict> static Graph from_any_dict(){

            return Graph(std::make_unique<Dict<Id, VertexPtr>>());

        }

        Graph(const IDictionary<Id, T>& dict) : Graph(){

            const ArraySequence<Id>& keys = dict.get_keys();
            size_t keys_count = keys.get_length();

            for (size_t i = 0; i < keys_count; ++i){

                add_vertex(keys[i], dict.get(keys[i]));

            }

        }

        void add_vertex(const Id& id, const T& value){

            if (vertices->contains_key(id)){

                throw vertex_already_exists("Vertex ID already exists");

            }

            auto vertex = std::make_shared<Vertex>(id, value);
            vertices->add(id, vertex);

        }

        void add_edge(const Id& id_from, const Id& id_to, const E& value){

            if (!(vertices->contains_key(id_from) && vertices->contains_key(id_to))){

                throw vertex_doesnt_exist("One of the vertices doesn`t exist");

            }

            auto from = vertices->get(id_from);
            auto to = vertices->get(id_to);

            auto edge = std::make_shared<Edge>(from, to, value);

            from->outgoing_edges.append(edge);
            to->incoming_edges.append(edge);

            ++adjacency_count;

        }

        void remove_edge(const Id& id_from, const Id& id_to, const E& value){

            if (!(vertices->contains_key(id_from) && vertices->contains_key(id_to))){

                throw vertex_doesnt_exist("One of the vertices doesn`t exist");

            }

            auto from = vertices->get(id_from);
            auto to = vertices->get(id_to);

            size_t outg_count = from->outgoing_edges.get_length();

            for (size_t i = 0; i < outg_count; ++i){

                auto edge = from->outgoing_edges[i];

                if ((edge->to.lock() == to) && (edge->value == value)){

                    size_t inc_count = to->incoming_edges.get_length();

                    for (size_t j = 0; j < inc_count; ++j){

                        if (to->incoming_edges[j] == edge){

                            to->incoming_edges.remove_at(j);
                            from->outgoing_edges.remove_at(i);
                            --adjacency_count;

                            return;

                        }

                    }

                }

            }

            throw edge_doesnt_exist("Edge doesn`t exist");

        }

        void remove_vertex(const Id& id){

            if (!vertices->contains_key(id)){

                throw vertex_doesnt_exist("Vertex doesn`t exist");

            }

            auto vertex = vertices->get(id);
            size_t outg_count = vertex->outgoing_edges.get_length();
            
            for (size_t i = 0; i < outg_count; ++i){

                auto edge = vertex->outgoing_edges[0];
                remove_edge(id, edge->to.lock()->id, edge->value);

            }

            size_t inc_count = vertex->incoming_edges.get_length();

            for (size_t i = 0; i < inc_count; ++i){

                auto edge = vertex->incoming_edges[0];
                remove_edge(edge->from.lock()->id, id, edge->value);

            }

            vertices->remove(id);

        }

        size_t get_vertex_count() const{

            return vertices->get_count();

        }

        size_t get_edge_count() const{

            return adjacency_count;

        }

        bool contains_vertex(const Id& id) const{

            return vertices->contains_key(id);

        }

        bool contains_edge(const Id& id_from, const Id& id_to, const std::optional<E>& value = std::nullopt) const{

            if (!(contains_vertex(id_from) && contains_vertex(id_to))){

                return false;

            }

            auto to = vertices->get(id_to);
            const auto& edges = vertices->get(id_from)->outgoing_edges;
            size_t outg_edges_len = edges.get_length();

            for (size_t i = 0; i < outg_edges_len; ++i){

                if (edges[i]->to.lock() == to){

                    if (!(value.has_value()) || (edges[i]->value == value.value())){

                        return true;

                    }

                }

            }

            return false;

        }

        const T& get_vertex(const Id& id) const{

            if (!(contains_vertex(id))){

                throw vertex_doesnt_exist("Vertex doesn`t exist");

            }

            return vertices->get(id)->value;

        }

        void set_vertex(const Id& id, const T& value){

            if (!(contains_vertex(id))){

                throw vertex_doesnt_exist("Vertex doesn`t exist");

            }

            vertices->get(id)->value = value;

        }

        ArraySequence<std::pair<Id, T>> get_vertices() const{

            ArraySequence<std::pair<Id, T>> res;
            ArraySequence<Id> vrt_keys = vertices->get_keys();

            size_t vrt_keys_count = vrt_keys.get_length();

            for (size_t i = 0; i < vrt_keys_count; ++i){

                res.append(std::make_pair(vrt_keys[i], vertices->get(vrt_keys[i])->value));

            }

            return res;

        }

        ArraySequence<std::tuple<Id, Id, E>> get_edges(std::optional<Id> id_from = std::nullopt, 
            std::optional<Id> id_to = std::nullopt) const{

            if (!((!id_from.has_value() || (contains_vertex(id_from.value()))) && (!id_to.has_value() || contains_vertex(id_to.value())))){

                throw vertex_doesnt_exist("One of the vertices doesn`t exist");

            }

            ArraySequence<std::tuple<Id, Id, E>> edges;

            if (!id_from.has_value() && id_to.has_value()){

                const ArraySequence<EdgePtr>& inc_edges = vertices->get(id_to.value())->incoming_edges;
                size_t inc_edges_count = inc_edges.get_length();

                for(size_t i = 0; i < inc_edges_count; ++i){

                    edges.append(std::make_tuple(inc_edges[i]->from.lock()->id, id_to.value(), inc_edges[i]->value));

                }

                return edges;

            }

            ArraySequence<Id> ids_from;

            if (id_from.has_value()){

                ids_from.append(id_from.value());

            }
            else{

                ids_from = vertices->get_keys();

            }

            size_t ids_from_len = ids_from.get_length();

            for (size_t i = 0; i < ids_from_len; ++i){

                const ArraySequence<EdgePtr>& outg_edges = vertices->get(ids_from[i])->outgoing_edges;
                size_t outg_edges_len = outg_edges.get_length();

                for (size_t j = 0; j < outg_edges_len; ++j){

                    if (!id_to.has_value() || (outg_edges[j]->to.lock()->id == id_to.value())){

                        edges.append(std::make_tuple(ids_from[i], outg_edges[j]->to.lock()->id, outg_edges[j]->value));

                    }

                }
        
            }

            return edges;

        }

        void set_edge(const Id& id_from, const Id& id_to, const E& old_value, const E& new_value){

            if (!(contains_vertex(id_from) && contains_vertex(id_to))){

                throw vertex_doesnt_exist("One of the vertices doesn`t exist");

            }

            ArraySequence<EdgePtr>& outg_edges = vertices->get(id_from)->outgoing_edges;
            size_t outg_edges_len = outg_edges.get_length();

            for (size_t i = 0; i < outg_edges_len; ++i){

                if ((outg_edges[i]->to.lock()->id == id_to) && (outg_edges[i]->value == old_value)){

                    outg_edges[i]->value = new_value;
                    
                    return;

                }

            }

            throw edge_doesnt_exist("Edge doesn`t exist");

        }

        size_t get_out_degree(const Id& id) const{

            if (!(contains_vertex(id))){

                throw vertex_doesnt_exist("Vertex doesn`t exist");

            }

            return  vertices->get(id)->outgoing_edges.get_length();

        }

        size_t get_in_degree(const Id& id) const{

            if (!(contains_vertex(id))){

                throw vertex_doesnt_exist("Vertex doesn`t exist");

            }

            return vertices->get(id)->incoming_edges.get_length();

        }

        bool is_empty() const{

            return (vertices->get_count() == 0);

        }

        void clear(){

            vertices->clear();
            adjacency_count = 0;

        }

};