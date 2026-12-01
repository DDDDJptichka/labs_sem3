#pragma once

#include "Graph.hpp"
#include "Tape.hpp"
#include "State.hpp"
#include "Command.hpp"

template <typename T> class TuringMachine{

    private:

        Graph<T, State, Command> graph;
        Tape tape;

        size_t id_curr_state = 0;

};