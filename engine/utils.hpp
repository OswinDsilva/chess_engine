#ifndef UTILS_HPP
#define UTILS_HPP

#include<string>

#include "types.hpp"
#include "board.hpp"

inline void not_empty(std::string s, std::string name){
    if(s.empty()){
        throw EmptyValueError(name.c_str());
    }
}

PieceMetaData determine_piece_metadata_from_fen(char c);

void display_board(Board& b);

#endif
