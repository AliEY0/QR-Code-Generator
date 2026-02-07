#pragma once

class GaloisField
{
private:
    int val;
public:
    GaloisField operator+(GaloisField otherGF);
    void set(int x);
    int get();
    
    GaloisField(int x);
   
};

