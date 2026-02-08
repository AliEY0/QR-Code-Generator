#pragma once
#include <vector>


class LogTables
{
private:
    void generateLog();
    void generateAntiLog();
    
    
public:
    void printTable(std::vector<int> table,  int type);
    std::vector<int> Log;
    std::vector<int> AntiLog;
    int Mul(int a, int b);
    LogTables();
    ~LogTables();
};

