#include "LogTables.hpp"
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
void LogTables::generateLog(){
    int n = 1;
    for(int i = 0; i < 256; i++){
        Log.push_back(n);
        n<<=1;
        if(n > 255) n = (n ^ 285);
    }    
}
void LogTables::generateAntiLog(){
    std::vector<std::pair<int, int>> vpii;
    int n = 1;
    for(int i = 0; i < 256; i++){
        vpii.push_back({i, n});
        n<<=1;
        if(n > 255) n = (n ^ 285);
    }    
    std::sort(vpii.begin(), vpii.end(), [](std::pair<int, int> &left, std::pair<int, int> &right) {
        return left.second < right.second;
    });
    for(int i = 0; i < vpii.size(); i++){
        AntiLog.push_back(vpii[i].first);
    }
    //AntiLog.erase(AntiLog.begin());
    AntiLog[1] = 0;
    AntiLog[0] = 0;
    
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
    generateLog();
    generateAntiLog();
    
}

LogTables::~LogTables()
{
}
