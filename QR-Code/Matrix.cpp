#include "Matrix.hpp"


void Matrix::printTerminal(){
    int som = 0;
    for(int i = 0; i < 33; i++){
        som+=33;
        for(int j = 0; j < 33; j++)
            std::cout << matrix[i][j];
        std::cout << "\n";
    }
    //std::cout << som << "\n";
}

void Matrix::AddFinderPatterns(int startRow, int startCol, int length, bool square){
    for(int i  = 0; i < length; i++)
        matrix[startRow][i + startCol] = 5;
    for(int i  = 0; i < length; i++)
        matrix[startRow + i][startCol] = 5;
    for(int i  = 0; i < length; i++)
        matrix[startRow + i][startCol+(length - 1)] = 5;
    for(int i  = 0; i < length; i++)
        matrix[startRow+(length - 1)][startCol + i] = 5;
    
    if(square)
        matrix[(startRow + length / 2)][(startCol + length / 2)] = 1;
}
void Matrix::AddSeperators(int startRow, int startCol, int length, bool horizontal){
    if(horizontal){
        for(int i  = 0; i < length; i++)
            matrix[startRow][i + startCol] = 2;
    }else{
        for(int i  = 0; i < length; i++)
            matrix[startRow + i][startCol] = 2;
    }
}
void Matrix::AddAlignmentPattern(int startRow, int startCol, int length){
    for(int i  = 0; i < length; i++)
        matrix[startRow][i + startCol] = 3;
    for(int i  = 0; i < length; i++)
        matrix[startRow + i][startCol] = 3;
    for(int i  = 0; i < length; i++)
        matrix[startRow + i][startCol+(length - 1)] = 3;
    for(int i  = 0; i < length; i++)
        matrix[startRow+(length - 1)][startCol + i] = 3;
    
    matrix[(startRow + length / 2)][(startCol + length / 2)] = 3;
}

void Matrix::AddTimingPattern(int length){
    for(int i = 0; i < length; i++){
        if(i % 2 == 0)
            matrix[6][8 +i] = 9;
        else
            matrix[6][8 +i] = 2; //4 == 0
    }
    for(int i = 0; i < length; i++){
        if(i % 2 == 0)
            matrix[8+i][6] = 9;
        else
            matrix[8+i][6] = 2; //4 == 0
    }
}
void Matrix::ReserveFormatInfo(int startRow, int startCol, int length, bool horizontal){
    if(horizontal){
        for(int i  = 0; i < length; i++)
            matrix[startRow][i + startCol] = 4;
    }else{
        for(int i  = 0; i < length; i++)
            matrix[startRow + i][startCol] = 4;
    }
}
void Matrix::ReserveBlock(std::vector<std::pair<int, int>> vpii, int symbol){
    //vpii[0] = topleft
    //vpii[1] = topright
    //vpii[2] = bottomleft
    //vpii[3] = bottompright
    int numRows = vpii[1].first - vpii[0].first;
    int numCols = vpii[1].second - vpii[0].second;

    for(int i = 0; i < numRows; i++){
        for(int j = 0; j < numCols; j++){
            matrix[vpii[0].first + i][vpii[0].second + j] = symbol;
        }
    }
    
    //for(int i = 0; i < )
}

void Matrix::PlaceBits(int startRow, int startCol){

    //1, 3, 9, 6 -> zwart 
    //2, 5, 7 -> wit
    bool boven = true;
    int col = startCol;

    
  
    int index= 0;
    int test = 0;
    while(test < 16){
        if(startCol == 6){
            startCol -= 1;
        }
        if(boven){
            for(int i = 32; i >= 0; i--){
                for(int j = 0; j < 2; j++){
                    if(matrix[i][startCol - j] == 0){
                        matrix[i][startCol - j] = (message[index] - '0');
                        index++;
                    }
                }

            }
        }else{
            for(int i = 0; i < 33; i++){
                for(int j = 0; j < 2; j++){
                    if(matrix[i][startCol - j] == 0){
                        matrix[i][startCol - j] = (message[index] - '0');
                        index++;
                    }
                }
            }
        }
        boven = !boven;
        startCol -= 2;
        test++;
        std::cout << index << "\n";
    }
    
    //startCol-=2;
    
    


/*
    for(int i = 0; i < message.size(); i++){
        for(int i = 0; i < 2; i++){
            if(boven) {
                for(int i = startRow)
            }else{

            }
        }
        startCol -= 2;
    }*/
}


void Matrix::Mask1() {
    for (int r = 0; r < 33; r++) {
        for (int c = 0; c < 33; c++) {
            if (matrix[r][c] == 0 || matrix[r][c] == 1) {
                if (r % 2 == 0) {           
                    matrix[r][c] ^= 1;      
                }
            }
        }
    }
}


void Matrix::draw_grid(SDL_Renderer *renderer) {
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderClear(renderer);
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0);
    for (int i = 0; i < 33; i++) {
        for (int j = 0; j < 33; j++) {
            if (matrix[i][j] % 2 == 1) {
                SDL_Rect cell = { j * 10, i * 10, 10, 10 };
                SDL_RenderFillRect(renderer, &cell);
            }
        }
    }
    SDL_RenderPresent(renderer);
}


int Matrix::draw() {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        printf("SDL_Init Error: %s\n", SDL_GetError());
        return 1;
    }
    SDL_Window *win = SDL_CreateWindow("Ali's",    
                                       SDL_WINDOWPOS_CENTERED,
                                       SDL_WINDOWPOS_CENTERED,
                                       330, 330, SDL_WINDOW_SHOWN);
    
    SDL_Renderer *ren = SDL_CreateRenderer(win, -1, SDL_RENDERER_ACCELERATED);
 
    int running = 1;
    SDL_Event e;

    while (running) {
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) running = 0;
        }
        draw_grid(ren);          
    }
    SDL_DestroyRenderer(ren);
    SDL_DestroyWindow(win);
    SDL_Quit();
    return 0;
}

void Matrix::PlaceFormatBits() {
    std::string format = "001001110111110"; 
    std::vector<std::pair<int,int>> pos1 = {{8, 0},{8, 1},{8, 2},{8, 3},{8, 4},{8, 5}, {8, 7},{8, 8},{7, 8},{5, 8},{4, 8},{3, 8},{2, 8},{1, 8},{0, 8}};
    std::vector<std::pair<int,int>> pos2 = {{32, 8}, {31, 8}, {30, 8}, {29, 8}, {28, 8}, {27, 8}, {26, 8}, {8, 32}, {8, 31}, {8, 30}, {8, 29}, {8, 28}, {8, 27}, {8, 26}};

    for (int i = 0; i < 15; i++) {
        matrix[pos1[i].first][pos1[i].second] = format[i] - '0';
        matrix[pos2[i].first][pos2[i].second] = format[i] - '0';
    }
}

void Matrix::generate(){
    ReserveBlock({{1, 1}, {6, 6}}, 6);
    ReserveBlock({{1, 26}, {6, 32}}, 6);
    ReserveBlock({{1, 1}, {6, 6}}, 6);
    ReserveBlock({{26, 1}, {32, 6}}, 6);



    AddFinderPatterns(0, 0, 7, false);
    AddFinderPatterns(33- 7,  0, 7, false);
    AddFinderPatterns(0,  33-7, 7, false);
    

    AddFinderPatterns(2, 2, 3, true);
    AddFinderPatterns(28, 2, 3, true);
    AddFinderPatterns(2, 28, 3, true);
    

    AddSeperators(7, 0, 8, true);
    AddSeperators(0, 7, 8, false);
    AddSeperators(25, 0, 8, true);
    AddSeperators(25, 7, 8, false);
    AddSeperators(7, 25, 8, true);
    AddSeperators(0, 25, 8, false);
    ReserveBlock({{24,24}, {29, 29}}, 2);
    AddAlignmentPattern(24, 24, 5);
   

    ReserveFormatInfo(8, 0, 9, true);
    ReserveFormatInfo(0, 8, 9, false);
    ReserveFormatInfo(25, 8, 8, false);
    ReserveFormatInfo(8, 25, 8, true);
    AddTimingPattern(17);
    matrix[25][8] = 1;
    /*
    std::pair<int, int> topLeft {22, 0};
    std::pair<int, int> topRight {22, 6};
    std::pair<int, int> bottomLeft {22 + 3, 0};
    std::pair<int, int> bottomRight {22 + 3, 0 + 6};
    */
    //ReserveBlock({{22, 0}, {25, 6}}, 6);
    //ReserveBlock({{0, 22},  {6, 25}}, 6);
    PlaceBits(32,32);
    Mask1();
    PlaceFormatBits();   

    printTerminal();

    draw();
}


Matrix::Matrix(std::string msg)
{
    matrix = std::vector<std::vector<int>>(33, std::vector<int>(33, 0));
    message = msg;
    generate();
}


