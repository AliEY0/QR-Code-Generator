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
    std::string message = "http://involved-it.be/" + rndStr.generate();
    
    std::cout << message << " bericht\n";


    if(message.size() <= 34){
        Generator gen {};
        std::string str = gen.FixFinalString(message);
        Matrix qr {str};
    }else{
        std::cout << message.size() << "\n";
        std::cout << "Input is te groot (max 34 characters)";
    }   
    return 0;
}