#include<sstream>
#include<string>
#include<vector>
#include<algorithm>
#include<bitset>

#include "parser.hpp"
#include "types.hpp"
#include "utils.hpp"
#include "board.hpp"

Parser::Parser() {}

void Parser::convert_fen_position_to_bits(Board& b, std::string position){
    int row = 7;
    int col = 0;
    for(auto x: position){
        if(x == '/'){
            row--;
            col = 0;
        }else if(isdigit(x)){
            col += (x - '0');
        }else{
            PieceMetaData p = determine_piece_metadata_from_fen(x);
            u64 mask = (u64)1 << (row*8+col);
            b.pieces[static_cast<int> (p.first)] |= mask;
            b.color_board[static_cast<int> (p.second)] |= mask;
            col++;
        }
    }
    b.board = b.color_board[0] | b.color_board[1];
}

FENGameMetaData Parser::parse_fen(Board& b, std::string input){
    // Default game state
    FENGameMetaData FGMD({"rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR", "w", "KQkq" ,"-" ,"0" ,"1"});
    
    // Custom start state
    if(!input.empty()){

        std::vector<std::string> tokens;
        std::stringstream ss(input);

        /* 
        Split the string into it's parts
        0 -> positions
        1 -> starting color
        2 -> castling
        3 -> enpassant square
        4 -> half move
        5 -> full move clock
        */
        std::string t;
        while(ss >> t){
            tokens.push_back(t);
        }
    
        if(tokens.size() != 6){
            throw InvalidArgumentError("tokens");
        }

        if(std::count(tokens[0].begin(), tokens[0].end(), '/') != 7){
            throw InvalidArgumentError("positions");
        }

        if(tokens[1].length() != 1){
            std::cout<<tokens[1];
            throw InvalidArgumentError("starting color");
        }

        if(tokens[2].length() != 4){
            throw InvalidArgumentError("castling");
        }

        FGMD = FENGameMetaData(tokens);

    }
    
    convert_fen_position_to_bits(b, FGMD.position);
    return FGMD;
}

