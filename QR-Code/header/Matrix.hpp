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
    std::string Ipath;
    std::vector<std::vector<int>> matrix;
    void draw_grid(SDL_Renderer *renderer);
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
    int draw();
    void exportPNG(SDL_Renderer *renderer);
    
    
    void Generate();


    int CELLSIZE = 10;
    int SQUARESIZE = 5;
    
public:
    Matrix(std::string msg, int cellSize, int squareSize, std::string imagePath);
    
    
    void DrawRoundedCorners(SDL_Renderer *renderer);
};


