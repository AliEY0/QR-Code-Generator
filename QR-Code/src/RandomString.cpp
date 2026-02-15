#include "../header/RandomString.hpp"



std::string RandomString::generate(){
    std::string rndStr = "";

    std::vector<char> charSet;
    int asciiA = (int)'A';
    int asciia = (int)'a';
    for(int i = 0; i < 26; i++){
        charSet.push_back((char)(asciiA+i));
        charSet.push_back((char)(asciia+i));
    }
    for(int i = 0; i < 10; i++)
        charSet.push_back((char)(i + '0'));
    
    // Source - https://stackoverflow.com/a/13445752
    // Posted by Cornstalks, modified by community. See post 'Timeline' for change history
    // Retrieved 2026-02-15, License - CC BY-SA 4.0
    for(int i = 0; i < maxLength; i++){
        std::random_device seed;
        std::mt19937 gen{seed()}; // seed the generator
        std::uniform_int_distribution<> dist{0, charSet.size() - 1}; // set min and max
        int guess = dist(gen); // generate number
        rndStr+= charSet[guess];
    }
    return rndStr;
}

RandomString::RandomString(int length)
{
    maxLength = length;
}

RandomString::~RandomString()
{
}
