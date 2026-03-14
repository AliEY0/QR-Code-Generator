#pragma once

#include <string>
#include <vector>
#include <iostream>
class Generator
{
private:
    int convertBin8StringToInt(std::string str);
    std::string convertCharToBinary_8(char c);
    std::string createEncodedMessageWord(std::string message);
    std::vector<std::vector<std::string>> DividedIntoBlocks(std::string encodedmessage);
    void multPolynomial(std::vector<int>& vi, int times);
    std::vector<int> multiplyBlock(std::vector<std::string> vs);
    std::vector<std::vector<int>> GetECPoly(std::vector<std::vector<std::string>> vs);
    std::vector<int> InterLeaveDataAndECC(std::vector<std::vector<std::string>> vs, std::vector<std::vector<int>> vvi);
    std::vector<int> generatorPolynomial_16 {1, 59, 13, 104, 189, 68, 209, 30, 8, 163, 65, 41, 229, 98, 50, 36, 59};
    void CompareStrings(std::string cmp, std::string str);
public:
    std::string FixFinalString(std::string message);
    Generator();
    
};

