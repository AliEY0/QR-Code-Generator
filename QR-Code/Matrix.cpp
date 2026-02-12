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
        matrix[(startRow + length / 2)][(startCol + length / 2)] = 5;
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


void Matrix::Mask0() {
    for (int r = 0; r < 33; r++) {
        for (int c = 0; c < 33; c++) {
            if (matrix[r][c] == 0 || matrix[r][c] == 1) {
                if ((r + c) % 2 == 0) {           
                    matrix[r][c] ^= 1;      
                }
            }
        }
    }
}

void Matrix::Mask1() {
    for (int r = 0; r < 33; r++) {
        for (int c = 0; c < 33; c++) {
            if (matrix[r][c] == 0 || matrix[r][c] == 1) {
                if (r  % 2== 0) {           
                    matrix[r][c] ^= 1;      
                }
            }
        }
    }
}

void Matrix::Mask2() {
    for (int r = 0; r < 33; r++) {
        for (int c = 0; c < 33; c++) {
            if (matrix[r][c] == 0 || matrix[r][c] == 1) {
                if (c  %  3== 0) {           
                    matrix[r][c] ^= 1;      
                }
            }
        }
    }
}
void Matrix::Mask3() {
    for (int r = 0; r < 33; r++) {
        for (int c = 0; c < 33; c++) {
            if (matrix[r][c] == 0 || matrix[r][c] == 1) {
                if ((c + r)  % 3== 0) {           
                    matrix[r][c] ^= 1;      
                }
            }
        }
    }
}
void Matrix::Mask4() {
    for (int r = 0; r < 33; r++) {
        for (int c = 0; c < 33; c++) {
            if (matrix[r][c] == 0 || matrix[r][c] == 1) {
                if (((r / 2) + (c / 3)) % 2 == 0) {           
                    matrix[r][c] ^= 1;      
                }
            }
        }
    }
}
void Matrix::Mask5() {
    for (int r = 0; r < 33; r++) {
        for (int c = 0; c < 33; c++) {
            if (matrix[r][c] == 0 || matrix[r][c] == 1) {
                if ((((r * c ) % 2) + ((r * c) % 3)) == 0){          
                    matrix[r][c] ^= 1;      
                }
            }
        }
    }
}
void Matrix::Mask6() {
    for (int r = 0; r < 33; r++) {
        for (int c = 0; c < 33; c++) {
            if (matrix[r][c] == 0 || matrix[r][c] == 1) {
                if((((r * c ) % 2) + ((r * c) % 3)) % 2 == 0){         
                    matrix[r][c] ^= 1;      
                }
            }
        }
    }
}
void Matrix::Mask7() {
    for (int r = 0; r < 33; r++) {
        for (int c = 0; c < 33; c++) {
            if (matrix[r][c] == 0 || matrix[r][c] == 1)  {
                if((((r + c ) % 2) + ((r * c) % 3)) % 2 == 0) {           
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
std::string formatBits[8] = {
    //https://www.thonky.com/qr-code-tutorial/format-version-tables ltr mss lezen
    "001011010001001", 
    "001001110111110", 
    "001110011100111", 
    "001100111010000", 
    "000011101100010", 
    "000001001010101", 
    "000110100001100", 
    "000100000111011"  
};
void Matrix::PlaceFormatBits(int n) {
    std::string format = formatBits[n];
    
    for(int i = 0; i < 8; i++){
        if(i < 7) matrix[32 - i][8] = (format[i] - '0');
        matrix[8][25 + i] = (format[7 + i] - '0');
    }

    int index = 0;
    for(int i = 0; index < 8; i++){
        if(matrix[8][i] == 4){
            matrix[8][0 + i] = (format[index] - '0');
            index++;
        }    
    }
   
    matrix[8][8] = (format[7] - '0');
    matrix[7][8] = (format[8] - '0');
    for(int i = 0; i < 6; i++){
        matrix[5 - i][8] = (format[9 + i] - '0');
    }
   
   
  
}
void Matrix::Mask(int index){
    //index = 5;
    for(int r = 0; r < 33; r++){
        for (int c = 0; c < 33; c++){
            if(matrix[r][c] == 0 || matrix[r][c] == 1){
                switch (index){
                    case 0:
                        if ((r + c) % 2 == 0) {           
                            matrix[r][c] ^= 1;      
                        }
                        //Mask0();
                        break;
                    case 1:
                        //Mask1();
                        if (r  % 2== 0) {           
                            matrix[r][c] ^= 1;      
                        }
                        break;
                    case 2:
                        //Mask2();
                        if (c  %  3== 0) {           
                            matrix[r][c] ^= 1;      
                        }
                        break;
                    case 3:
                        //Mask3();
                        if ((c + r)  % 3== 0) {           
                            matrix[r][c] ^= 1;      
                        }
                        break;
                    case 4:
                        //Mask4();
                        if (((r / 2) + (c / 3)) % 2 == 0) {           
                            matrix[r][c] ^= 1;      
                        }
                        break;
                    case 5:
                        //Mask5();
                        if ((((r * c ) % 2) + ((r * c) % 3)) == 0){          
                            matrix[r][c] ^= 1;      
                        }
                        break;
                    case 6:
                        //Mask6();
                        if((((r * c ) % 2) + ((r * c) % 3)) % 2 == 0){         
                            matrix[r][c] ^= 1;      
                        }
                        break;
                    case 7:
                        //Mask7();
                        if((((r + c ) % 2) + ((r * c) % 3)) % 2 == 0) {           
                            matrix[r][c] ^= 1;      
                        }
                        break;
                }
            }
        }
    }
    /*
    switch (index) {
        case 0:
            Mask0();
            break;
        case 1:
            Mask1();
            break;
        case 2:
            Mask2();
            break;
        case 3:
            Mask3();
            break;
        case 4:
            Mask4();
            break;
        case 5:
            Mask5();
            break;
        case 6:
            Mask6();
            break;
        case 7:
            Mask7();
            break;
        }
            */

}
void Matrix::PlaceAndMask(int pattern){
    int index = 0;
    int ans = 1000000;
    int pat = -1;
    while(index < 8){
        std::vector<std::vector<int>> ccMatrix = matrix;
        Mask(index);
        int score = evaluatePenaltyScore(matrix);
        std::cout << "Mask Pattern: " << index << " = " << score << "\n";
        if(score < ans){
            ans = score;
            pat = index;
        }
        matrix = ccMatrix;
        index++;
    }
    std::cout << "Chosen Pattern: " << pat << "\n";
    pat = 6;
    pat = 4;
    Mask(pat);
    //1, 2
    //Mask(1);

    PlaceFormatBits(pat);
}
int Matrix::evaluatePenaltyScore(std::vector<std::vector<int>> mat){
    
    int n = 33;
    int horizontal = 0;
    int vertical = 0;

    for(int i = 0; i < n; i++){
        int curValHor = mat[i][0];
        int curvalVer = mat[0][i];
        int telHor = 0;
        int telVer = 0;
        
        for(int j = 0; j < mat[i].size(); j++){
            if(mat[j][i] == curvalVer){
                telVer++;
            }else{
                curvalVer = mat[j][i];
                telVer = 1;
            }
            if(telVer == 5){
                vertical += 3;
            }
            if(telVer > 5)
                vertical++;

            if(mat[i][j] == curValHor){
                telHor++;
            }else{
                curValHor = mat[i][j];
                telHor = 1;
            }
            if(telHor == 5){
                horizontal += 3;
            }
            if(telHor > 5)
                horizontal++;
        }
    }

    int tel = 0;
    for(int i = 0; i < n - 2; i++){
        for(int j = 0; j < n - 2; j++){
            int som = mat[i][j] + mat[i + 1][j] + mat[i + 1][j + 1] + mat[i][j + 1]; 
            if(som == 0 || som == 4)
                tel++;
        }
    }
    int eleven = 0;
    std::vector<std::vector<int>> bad {{1, 0, 1, 1, 1, 0, 1, 0, 0, 0, 0}, {0, 0, 0, 0, 1, 0, 1, 1, 1, 0, 1}};
    for(int i = 0; i < n; i++){
        for(int j = 0; j < (n - 11); j++){
            /*
            int leftH = 0, rightH = 0; 
            int leftV = 0, rightV = 0; 
            */
            std::vector<int> values {0, 0, 0, 0};
            for(int k = 0; k < 11; k++){
                if(mat[i][j + k] == bad[0][k])values[0]++;
                if(mat[i][j + k] == bad[1][k])values[1]++;
                if(mat[j + k][i] == bad[0][k])values[2]++;
                if(mat[j + k][i] == bad[1][k])values[3]++;
            }
            for(int x : values)
                if(x == 11) eleven++;
        }
    }
   

    int light = 0, dark = 0;
    for(int i = 0; i < 33; i++){
        for(int j = 0; j < 33; j++)
            if(mat[i][j] % 2) dark++;
            else light++;
    }
    double calc = (double)dark / ((double)light + (double)dark) * 100;
    int divCalc = (int)calc / 5;
    int pen = std::min(std::abs((divCalc * 5) - 50) / 5,    std::abs((divCalc + 1) * 5 - 50) / 5);



    
    std::cout << calc << "\n";
    std::cout << pen << "\n";
    
    std::cout << "Eleven: " << eleven << "\n";
    std::cout << "Light cells: " << light << "\n";
    std::cout << "Dark cells: " << dark << "\n";
    std::cout << "Number 2x2 squares: " << tel << " " << tel * 3 <<  "\n";
    std::cout << "Current Score: " << (horizontal + vertical + (tel * 3) + (eleven * 40) + (pen * 10)) << "\n";
    
    return (horizontal + vertical + (tel * 3) + (eleven * 40) + (pen * 10));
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
    //Mask0();
    PlaceAndMask(2); 
    
     
    //matrix[0][0] = 5;
    //printTerminal();
    int squareSize = 7;
    //ReserveBlock({{33/ 2 - squareSize, 33/ 2 - squareSize}, {33/ 2 + squareSize, 33/ 2 + squareSize}}, 0);
    //evaluatePenaltyScore(matrix);
    draw();
    
}


Matrix::Matrix(std::string msg)
{
    matrix = std::vector<std::vector<int>>(33, std::vector<int>(33, 0));
    message = msg;
    generate();
}


