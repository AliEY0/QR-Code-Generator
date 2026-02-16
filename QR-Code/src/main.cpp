#include <iostream>
#include <cmath>
#include <vector>
#include <random>
#include <iostream>
#include "../header/LogTables.hpp"
#include "../header/Matrix.hpp"
#include "../header/Generator.hpp"
#include "../header/RandomString.hpp"



int main() {
    
    RandomString rndStr {5};
    //std::string message = "http://involved-it.be/" + rndStr.generate();
    std::string message = "youtube.com/watch?v=oHg5SJYRHA0";
    
    std::cout << message << " bericht\n";
    if(message.size() <= 34){
        Generator gen {};
        std::string str = gen.FixFinalString(message);
        const int CELLSIZE = 10;
        const int SQUARESIZE = 5;
        std::string ImagePath = "YT.png";
        //std::string ImagePath = ""; 
        
        Matrix qr {str, CELLSIZE, SQUARESIZE, ImagePath};

    }else{
        std::cout << message.size() << "\n";
        std::cout << "Input is te groot (max 34 characters)";
    }   
    return 0;
}