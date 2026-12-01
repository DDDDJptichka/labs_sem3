#pragma once

#include <optional>

#include "Graph.hpp"
#include "Tape.hpp"
#include "State.hpp"
#include "Command.hpp"

class TuringMachine{

    private:

        Graph<std::string, State, Command> graph;
        Tape tape;

        std::optional<std::string> id_curr_state = std::nullopt;


    public:

        void add_state(const State& state){

            graph.add_vertex(state.name, state);

        }

        void remove_state(const std::string& state_name){

            graph.remove_vertex(state_name);

        }

        bool containes_state(const std::string& state_name) const{

            return graph.contains_vertex(state_name);

        }

        ArraySequence<State> get_states() const{

            ArraySequence<State> states;
            auto vertices = graph.get_vertices();

            size_t vertices_count = vertices.get_length();

            for (size_t i = 0; i < vertices_count; ++i){

                states.append(vertices[i].second);

            }

            return states;

        }



};