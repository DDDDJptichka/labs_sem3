#pragma once

#include <string>
#include <exception>

class exception : public std::exception{

    protected:

        std::string message;

    public:

        explicit exception(const std::string &msg) : message(msg){}

        const char *what() const noexcept override{

            return message.c_str();

        }

};

class index_out_of_range : public exception{

    public:

        explicit index_out_of_range(const std::string &msg) : exception(msg){}

};

class empty_container : public exception{

    public:

        explicit empty_container(const std::string &msg) : exception(msg){}

};

class nullptr_argument : public exception{

    public:

        explicit nullptr_argument(const std::string &msg) : exception(msg){}

};

class not_usable : public exception{

    public:

        explicit not_usable(const std::string &msg) : exception(msg){}

};

class key_not_found : public exception{

    public:

        explicit key_not_found(const std::string &msg) : exception(msg){}

};

class key_already_exists : public exception{

    public:

        explicit key_already_exists(const std::string &msg) : exception(msg){}

};

class invalid_capacity : public exception{

    public:

        explicit invalid_capacity(const std::string &msg) : exception(msg){}

};

class vertex_doesnt_exist : public exception{

    public:

        explicit vertex_doesnt_exist(const std::string &msg) : exception(msg){}

};

class edge_doesnt_exist : public exception{

    public:

        explicit edge_doesnt_exist(const std::string &msg) : exception(msg){}

};

class wrong_delta_action : public exception{

    public:

        explicit wrong_delta_action(const std::string &msg) : exception(msg){}

};

class vertex_already_exists : public exception{

    public:

        explicit vertex_already_exists(const std::string &msg) : exception(msg){}

};

class not_determ_move : public exception{

    public:

        explicit not_determ_move(const std::string &msg) : exception(msg){}

};

class machine_not_started : public exception{

    public:

        explicit machine_not_started(const std::string &msg) : exception(msg){}

};