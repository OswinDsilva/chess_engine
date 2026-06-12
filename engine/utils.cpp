#include<bitset>

#include "utils.hpp"
#include "types.hpp"
#include "board.hpp"

// Macro to flip value
#define TOGGLE(x) (x = !x)

PieceMetaData determine_piece_metadata_from_fen(char c){
    Color color;
    Pieces piece;
    if(isupper(c)){
        color = Color::WHITE;
    }else{
        color = Color::BLACK;
    }
    c = tolower(c);
    switch(c){
        case 'k': 
            piece = Pieces::KING;
            break;
        case 'q':
            piece = Pieces::QUEEN;
            break;
        case 'b':
            piece = Pieces::BISHOP;
            break;
        case 'n':
            piece = Pieces::KNIGHT;
            break;
        case 'r':
            piece = Pieces::ROOK;
            break;
        case 'p':
            piece = Pieces::PAWN;
            break;
        default:
            throw InvalidArgumentError("position(letters)");
    }

    return {piece, color};
}

void display_board(Board& b){
    std::cout<<"\n==BOARD==\n";

    bool white_square = 0;
    for(int row=7;row>-0;row--){
        for(int col=0;col<8;col++){
            int var_color = -1;
            int var_piece = -1;
            TOGGLE(white_square);

            u64 temp = (u64)1 << (row*8 + col);
            // checks are done by bitwise AND with the main board and the board to be checked

            // check if white or black occupies this square
            for(Color itr_color : all_colors){
                u64 val = (temp & b.color_board[static_cast<int>(itr_color)]);
                if(val != 0){
                    var_color = static_cast<int>(itr_color);
                    break;
                } 
            }
            if(var_color == -1){
                if(white_square){
                    std::cout<<"□ ";
                }else{
                    std::cout<<"■ ";
                }
                continue;
            }

            // check if any piece ocucpies this square
            for(Pieces itr_pieces: all_pieces){
                u64 val = (temp & b.pieces[static_cast<int>(itr_pieces)]);
                if(val != 0){
                    var_piece = static_cast<int>(itr_pieces);
                    break;
                }
            }
            if(var_piece == -1){
                throw InvalidArgumentError("one of the boards during display_board()");
            }
            std::cout<<piece_to_char[var_piece][var_color]<<" ";
        }
        std::cout<<"\n";
        TOGGLE(white_square);
    }

    std::cout<<"=========\n";
}