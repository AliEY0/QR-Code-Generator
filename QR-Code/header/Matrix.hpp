#pragma once
#include <string>
#include <iostream>
#include <vector>
#include <ctime>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_rect.h>



class Matrix
{
private:
    std::string message;
    std::vector<std::vector<int>> matrix;
    void draw_grid(SDL_Renderer *renderer, char* path);
    void PlaceFormatBits(int pattern);
    void Mask(int index);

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
    void PlaceAndMask();
    int evaluatePenaltyScore(std::vector<std::vector<int>> mat);
    int draw(char* path);
    void exportPNG(SDL_Renderer *renderer);
    
    
    void Generate();


    const int CELLSIZE = 10;
    const int SQUARESIZE = 5;
    
public:
    Matrix(std::string msg);
    
    
    void DrawRoundedCorners(SDL_Renderer *renderer);
};


