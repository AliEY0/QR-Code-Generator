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
    int Div(int a, int b);
    std::vector<int> TranslateIntToAlpha(std::vector<int> vi);
    std::vector<int> TranslateAlphaToInt(std::vector<int> vi);

    LogTables();
    ~LogTables();
};

