#include "GaloisField.hpp"


GaloisField::GaloisField(int x)
{
    val = x;
}
void GaloisField::set(int x){
    val = x;
}
int GaloisField::get(){
    return val;
}

GaloisField operator+(GaloisField otherGF){
     + otherGF.get();
}