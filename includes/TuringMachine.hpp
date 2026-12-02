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

            if (id_curr_state.has_value() && (id_curr_state.value() == state_name)){

                id_curr_state = std::nullopt;

            }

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

        void add_transition(const std::string& from, const std::string& to, const Command& command){

            if (!(graph.contains_vertex(from) && graph.contains_vertex(to))){

                throw vertex_doesnt_exist("One of the states doesn`t exist");

            }

            auto cmds = graph.get_edges(from);
            size_t cmds_count = cmds.get_length();

            for (size_t i = 0; i < cmds_count; ++i){

                if ((command.read == std::get<2>(cmds.get(i)).read)){

                    throw not_determ_move("Transition with this read symbol already exists");

                }

            }

            graph.add_edge(from, to, command);

        }

        void remove_transition(const std::string& from, const std::string& to, const Command& command){

            graph.remove_edge(from, to, command);

        }

        ArraySequence<std::tuple<std::string, std::string, Command>> get_transitions() const{

            return graph.get_edges();

        }

        void load_word(const std::u32string& word){

            tape.load(word);
            id_curr_state = std::nullopt;

        }

        void set_start(const std::string& start_name){

            if (!graph.contains_vertex(start_name)){

                throw vertex_doesnt_exist("State doesn`rt exist");

            }

            id_curr_state = start_name;

        }

        bool make_step(){

            if (!id_curr_state.has_value()){

                throw machine_not_started("Machine isn`t started");

            }

            if (graph.get_vertex(id_curr_state.value()).is_final){

                return false;

            }

            ArraySequence<std::tuple<std::string, std::string, Command>> cmds = graph.get_edges(id_curr_state.value());
            char32_t curr_symbol = tape.read();
            size_t cmds_count = cmds.get_length();

            for (size_t i = 0; i < cmds_count; ++i){

                Command curr_command = std::get<2>(cmds[i]);
                Direction dir = curr_command.move;

                if (curr_symbol == curr_command.read){

                    tape.write(curr_command.write);
                    
                    if (dir == Direction::R){

                        tape.move_right();

                    }
                    else if (dir == Direction::L){

                        tape.move_left();

                    }
                    
                    id_curr_state = std::get<1>(cmds[i]);

                    return true;

                }

            }

            return false;

        }

        void run(size_t max_step_count){

            for (size_t i = 0; i < max_step_count; ++i){

                if (!make_step()){

                    return;

                }

            }

        }

        std::optional<std::string> get_curr_state() const{

            return id_curr_state;

        }

        const Tape& get_tape() const{

            return tape;

        }

        void clear(){

            graph.clear();
            tape.clear();
            id_curr_state = std::nullopt;

        }

};