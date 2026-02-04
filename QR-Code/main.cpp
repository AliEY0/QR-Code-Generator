#include <iostream>
#include <cmath>

void printbin(int n){
    
    std::cout << n << " -> ";
    for(int i = 7; i >= 0; i--){
        std::cout << (n & (1 << i) ? 1 : 0) << "";
    }    
    std::cout << "\n";
}

void galoisField(){
    int n = 1;
    for(int i = 0; i < 256; i++){
        std::cout << 2<<"^" <<i << " = " << n << "\n";
        n<<=1;
        if(n > 255) n = (n ^ 285);
    }
    
}

int main() {

    galoisField();
    int n = 256;
    printbin(n);
    printbin(285);
    std::cout << (n ^ 285) << "\n";
    return 0;
}