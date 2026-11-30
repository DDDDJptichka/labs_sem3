#pragma once

#include "Graph.hpp"
#include "Tape.hpp"
#include "State.hpp"
#include "Command.hpp"

class TuringMachine{

    private:

        Graph<State, Command> graph;
        Tape tape;

        size_t id_curr_state = 0;

};