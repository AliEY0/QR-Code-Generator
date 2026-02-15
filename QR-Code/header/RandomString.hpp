#pragma once
#include <string>
#include <random>
#include <vector>

class RandomString
{
private:
    int maxLength;

public:
    std::string generate();
    RandomString(int length);
    ~RandomString();
};