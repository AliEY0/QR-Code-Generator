#include "../header/LogTables.hpp"
#include <iostream>
#include <utility>
#include <algorithm>


void LogTables::printTable(std::vector<int> table, int type){
    for(int i = 0; i < table.size(); i++){
        if(type)
            std::cout << 2<<"^" <<i << " = " << table[i]  << "\n";
        else
            std::cout << "Integer: " <<i << " = " << table[i]  << "\n";
    }
}

int LogTables::Mul(int a, int b) {
        if(a == 0 || b == 0) return 0;
        return AntiLog[(Log[a] ^ Log[b]) % 255];
}

int LogTables::Div(int a, int b) {
        return AntiLog[(Log[a] + Log[b]) % 255];
}
std::vector<int> LogTables::TranslateIntToAlpha(std::vector<int> vi){
    std::vector<int> val(vi.size());
    for(int i = 0; i < vi.size(); i++){
        val[i] = (AntiLog[vi[i]]);
    }
    return val;
}

std::vector<int> LogTables::TranslateAlphaToInt(std::vector<int> vi){
    std::vector<int> val(vi.size());
    for(int i = 0; i < vi.size(); i++){
        val[i] = (Log[vi[i]]);
    }
    return val;
}

LogTables::LogTables()
{
    
}

LogTables::~LogTables()
{
}
