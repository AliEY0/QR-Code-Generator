#pragma once
#include <string>
#include <iostream>
#include <vector>
#include <SDL2/SDL.h>
class Matrix
{
private:
    std::string message;
    std::vector<std::vector<int>> matrix;
    void draw_grid(SDL_Renderer *renderer);
public:
    Matrix(std::string msg);
    int draw();
    
    void printTerminal();
    void AddFinderPatterns(int startRow, int startCol, int length, bool square);
    void AddSeperators(int startRow, int startCol, int length, bool horizontal);
    void AddAlignmentPattern(int startRow, int startCol, int length);
    void AddTimingPattern(int length);
    void ReserveFormatInfo(int startRow, int startCol, int length, bool horizontal);
    void PlaceBits(int startRow, int startCol);
    void ReserveBlock(std::vector<std::pair<int, int>> vpii, int symbol);
    bool isReserved(int r, int c);
    void reserveZeros(int startRow, int startCol, bool horizontal);
    void Mask1();
    void generate();
    void PlaceFormatBits();
};


