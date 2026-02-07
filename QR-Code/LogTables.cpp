#include "LogTables.hpp"
#include <iostream>

void LogTables::printTable(std::vector<int> table){
    for(int i = 0; i < table.size(); i++){
        std::cout << 2<<"^" <<i << " = " << table[i]  << "\n";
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

}
LogTables::LogTables()
{
    generateLog();
    generateAntiLog();
    
}

LogTables::~LogTables()
{
}
