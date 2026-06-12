#include<iostream>
#include<string>
#include<bitset>

#include "utils.hpp"
#include "types.hpp"
#include "parser.hpp"
#include "board.hpp"

int main(){
    std::string input;
    std::cout<<"Starting FEN string(if not default):";
    std::getline(std::cin, input);

    Board b;
        
    while(1){
        std::string choice;
        std::cout<<"Enter move";
        display_board(b);
        std::cin>>choice;
    }
}

