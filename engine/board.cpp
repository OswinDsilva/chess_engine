#include "board.hpp"
#include "types.hpp"
#include "parser.hpp"

Board::Board() {
    for(auto &x : color_board){
        x = 0;
    }
    for(auto &x: pieces){
        x = 0;
    }
    board = 0;
}

Board::Board(std::string input) : Board() {
    Parser p;

    FGMD = p.parse_fen(input);
}