#pragma once
#include <string>
#include <iostream>
#include <vector>

class Matrix
{
private:
    std::string message;
    std::vector<std::vector<int>> matrix;
    
public:
    Matrix(std::string msg);
    void draw();
    void printTerminal();
    void AddFinderPatterns(int startRow, int startCol, int length, bool square);
    void AddSeperators(int startRow, int startCol, int length, bool horizontal);
    void AddAlignmentPattern(int startRow, int startCol, int length);
    void AddTimingPattern(int length);
    void ReserveFormatInfo(int startRow, int startCol, int length, bool horizontal);

    void generate();
};


