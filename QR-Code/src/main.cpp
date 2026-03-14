#include <iostream>
#include <cmath>
#include <vector>
#include <random>
#include <iostream>
#include "../header/LogTables.hpp"
#include "../header/Matrix.hpp"
#include "../header/Generator.hpp"
#include "../header/RandomString.hpp"

std::string getMatrix(std::string message, std::string str, int CELLSIZE, int SQUARESIZE, std::string ImagePath){
    
    //std::string message = "youtube.com/watch?v=oHg5SJYRHA0";
    
    std::cout << message << " bericht\n";
    if(message.size() <= 34){
        
        //std::string ImagePath = ""; 
        
        Matrix qr {str, CELLSIZE, SQUARESIZE, ImagePath};
        std::string ans = "";
        for(std::vector<int> x : qr.matrix){
            for(int n : x )
                ans += ((n % 2) + '0');
        }
        return ans;

    }else{
        std::cout << message.size() << "\n";
        std::cout << "Input is te groot (max 34 characters)";
        return "";
    }   
}

int main() {
    RandomString rndStr {5};
    std::string message = "http://involved-it.be/" + rndStr.generate();
    Generator gen {};
    std::string str = gen.FixFinalString(message);
    const int CELLSIZE = 10;
    const int SQUARESIZE = 5;
    std::string ImagePath = "logos/YT.png";

    std::string matrix = getMatrix(message, str, CELLSIZE, SQUARESIZE, ImagePath);
    for(int i = 0; i < 33; i++){
        for(int j = 0; j < 33; j++){
            std::cout << matrix[i * 33 + j];
        }
        std::cout << "\n";
    }
    return 0;
}