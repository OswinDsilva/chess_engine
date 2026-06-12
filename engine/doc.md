Bit board with little endian 
https://www.chessprogramming.org/Square_Mapping_Considerations

use #ifndef over #pragma once

in [board.hpp](./board.hpp) , enpassant_square is the square the pawn will move to , in order to complete the en passant. it does not mean that en passant is possible. It just refers to the square a pawn will have to move to in order to complete enpassant

in [board.hpp](./board.hpp) , halfmove_clock is the number of moves since the last capture/ pawn move.

starting fen example 
rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1