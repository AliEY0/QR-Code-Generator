#include <iostream>
#include <cmath>
#include <vector>
#include <random>
#include <iostream>
#include "../header/LogTables.hpp"
#include "../header/Matrix.hpp"
#include "../header/Generator.hpp"
#include "../header/RandomString.hpp"


void CompareStrings(std::string cmp, std::string str){
    std::cout << "\n";
    cmp += "0000000";
    if(cmp == str){
        std::cout << "hetzelfde\n";
    }else{
        std::cout << "niet hetzelfded\n";
    }
        
    for(int i = 0; i < cmp.size(); i++){
        if(cmp[i] != str[i]){
            std::cout << "index: " << i << "\n";
        }
    }
}
int main() {
    Generator gen {};
    RandomString rndStr {5};
    std::string message = "http://involved-it.be/" + rndStr.generate();
    for(int i = 0; i< 100; i++){
        std::cout << rndStr.generate() << "\n";
    }
    std::cout << message << " bericht\n";
    std::string str = gen.FixFinalString(message);
    if(message.size() <= 34){
        //CompareStrings("01000000001001100001000111101100111101100101001011101100000100011001011011110110000100011110110011100111000101111110110000010001011001100000010000010001111011001100011111100101111011000001000101100110010101110001000111101100010000101000000011101100000100011110011011101100000100011110110001001101010101011100011001110100001000111110011000010100011000001001100111110101110100101000001100001001001100001011100100010101101100101010100010011010001110100010110100011011001000101000011011110010100110111001010001000000000001010100011110000111011011101100011111011111110110100100001110001010001110101011010111011100010010011010000110101010111011011111101001011100010100100011010001111111110111000000111010110010111001110110111110101110101010010001000101111101110100011101111101000101100000001110010101111110", str);        
        Matrix qr {str};
    }else{
        std::cout << message.size() << "\n";
        std::cout << "Input is te groot (max 34 characters)";
    }   
    return 0;
}