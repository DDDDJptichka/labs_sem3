#pragma once

#include <string>
#include <exception>

#include "Exception.hpp"
#include "HashTable.hpp"

class Tape{

    private:

        HashTable<size_t, char32_t> cells;//IDicitionary
        size_t head_pos = 0;
        static const char32_t blank_symbol = U'λ';
        static const char32_t left_marker = U'∂';

        static size_t tape_hash(size_t key){

            return key;

        }

    public:

        Tape(size_t bucket_count = 128) : cells(tape_hash, bucket_count){cells.add(0, left_marker);}

        char32_t read() const{

            return get_symbol_gui(head_pos);

        }

        void write(const char32_t& symbol){

            if ((head_pos == 0) || (symbol == left_marker)){

                if ((head_pos == 0) && (symbol == left_marker)){

                    return;

                }

                throw wrong_delta_action("∂ can`t be replaced or deleted");

            }

            if (symbol == blank_symbol){

                if (cells.contains_key(head_pos)){

                    cells.remove(head_pos);

                }

                return;

            }

            cells[head_pos] = symbol;

        }

        void move_right(){

            ++head_pos;

        }

        void move_left(){

            if (head_pos == 0){

                throw index_out_of_range("It`s impossible to move more left, than left marker");

            }

            --head_pos;

        }

        size_t get_head_pos() const{

            return head_pos;

        }

        void clear(){

            cells.clear();
            head_pos = 0;
            cells.add(0, left_marker);

        }

        void load(const std::u32string& word){

            for (const char32_t& symbol : word){

                if (symbol == left_marker){

                    throw wrong_delta_action("Invalid left marker position");

                }

            }

            clear();

            for (const char32_t& symbol : word){

                move_right();
                write(symbol);

            }

            head_pos = 0;

        }

        char32_t get_symbol_gui(size_t pos) const{

            if (!cells.contains_key(pos)){

                return blank_symbol;

            }

            return cells[pos];

        }

        std::u32string get_seg_gui(size_t from, size_t length) const{

            std::u32string seg;

            for (size_t i = from; i < from + length; ++i){

                seg += get_symbol_gui(i);

            }

            return seg;

        }

        static const char32_t get_blank_symbol(){

            return blank_symbol;

        }

        static const char32_t get_left_marker(){

            return left_marker;

        }

};

//Tape_gui
//детерминированность