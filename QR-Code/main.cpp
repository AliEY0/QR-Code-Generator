#include <iostream>
#include <cmath>
#include <vector>
#include "LogTables.hpp"


int convertBinStringToInt(std::string str){
    int ans = 0;
    for (int i = 0; i < 8; i++) {
        ans += (str[i] -'0') ? (1 << (7 - i)) : 0;
    }
    return ans;
}
std::string convertCharToBinary_8(char c){
    int val = (int)c;
    std::string res = "";
    for(int i = 7; i >= 0; i--){
        res += ((val & (1 << i)) ? '1' : '0');
    }
    return res;
}



int main() {
    LogTables log {};
    log.printTable(log.Log, 1);
    log.printTable(log.AntiLog, 0);
    
    return 0;
}