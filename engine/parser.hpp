#ifndef PARSER_HPP
#define PARSER_HPP

#include<string>

#include "types.hpp"
#include "board.hpp"

class Parser{
    private:
        void convert_fen_position_to_bits(Board& b, std::string position);

    public:
        Parser();

        FENGameMetaData parse_fen(Board& b, std::string input);

};

#endif