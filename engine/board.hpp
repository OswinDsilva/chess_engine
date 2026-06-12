#ifndef BOARD_HPP
#define BOARD_HPP

#include<string>

#include "types.hpp"

class Board{
    public:
        // each piece type has a board, each having one in the position they occupy
        u64 pieces[6];  

        // one for each color
        u64 color_board[2];

        // 1 for occupied / 0 for unoccupied
        u64 board;

        FENGameMetaData FGMD;

        Board();

        Board(std::string input);
    
    private:

    
};


#endif