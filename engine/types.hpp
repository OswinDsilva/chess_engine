#ifndef TYPES_HPP
#define TYPES_HPP

#include<cstdint>
#include<iostream>
#include<exception>
#include<vector>
#include<utility>


typedef uint64_t u64;


enum class Pieces{
    KING = 0,
    QUEEN = 1,
    BISHOP = 2,
    KNIGHT = 3,
    ROOK = 4,
    PAWN = 5,
};

const Pieces all_pieces[] = { 
    Pieces::KING, 
    Pieces::QUEEN, 
    Pieces::BISHOP, 
    Pieces::KNIGHT, 
    Pieces::ROOK, 
    Pieces::PAWN,
};


enum class Color{
    WHITE = 0,
    BLACK = 1,
};

const Color all_colors[] = {
    Color::WHITE,
    Color::BLACK,
};

inline std::string piece_to_char[6][2] = {
    {"♔","♚"},
    {"♕","♛"},
    {"♗","♝"},
    {"♘","♞"},
    {"♖","♜"},
    {"♙","♟"},
};


typedef std::pair<Pieces, Color> PieceMetaData;

struct FENGameMetaData{
    //update position only when needed
    std::string position;
    char active_color;
    std::string castling;
    std::string enpassant_square;
    int halfmove_clock;
    int fullmove_counter;

    FENGameMetaData() : 
        position("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR"),
        active_color('w'),
        castling("KQkq"),
        enpassant_square("-"),
        halfmove_clock(0),
        fullmove_counter(0) {}
    
    FENGameMetaData(std::vector<std::string> tokens) :
        position(tokens[0]),
        active_color(tokens[1][0]),
        castling(tokens[2]),
        enpassant_square(tokens[3]),
        halfmove_clock(std::stoi(tokens[4])),
        fullmove_counter(std::stoi(tokens[5])) {}

};



class EmptyValueError : public std::exception {
    private: 
        std::string err_msg;
    public:
        EmptyValueError(std::string msg) : err_msg(msg+" has empty value/s") {}

        const char* what() const noexcept {
            return err_msg.c_str();
        }
};

class InvalidArgumentError : public std::exception{
    private:
        std::string err_msg;
    public:
        InvalidArgumentError(std::string msg): err_msg(msg+" has received invalid value/s") {}

        const char* what() const noexcept override{
            return err_msg.c_str();
        }
};

#endif