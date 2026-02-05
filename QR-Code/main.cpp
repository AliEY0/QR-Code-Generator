#include <iostream>
#include <cmath>
#include <vector>



void galoisField(){
    int n = 1;
    for(int i = 0; i < 256; i++){
        std::cout << 2<<"^" <<i << " = " << n << "\n";
        n<<=1;
        if(n > 255) n = (n ^ 285);
    }    
}

std::vector<int> GenerateFiniteFieldReprentation(){
    int n = 1;
    std::vector<int> nums(256, 0);
    for(int i = 0; i < 256; i++){
        nums[n] = i;
        n<<=1;
        if(n > 255) n = (n ^ 285);
    }    
    return nums;
}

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

void TranslateBinaryToFiniteFieldReprentation(){
    std::vector<int> nums = GenerateFiniteFieldReprentation();
    std::vector<std::string> bins = {
        "01000001","11010110","10000111","01000111","01000111","00000111","00110011","10100010","11110010","11110110","00010111","01000110","00110110","11010010","11100110","11010110","00010111","01000110","10000110","00010110","11100110","01000111","01000110","01010110","00110110","10000010","11100110","11110111","00100110","01110010","11110000","11101100","00010001","11101100","00010001","11101100"
    };
    for(std::string str : bins){
        std::cout << nums[convertBinStringToInt(str)] << " ";
    }
    std::cout << "\n";
}

std::string TransformData(std::string str){
    std::vector<std::string> vs;
    std::string fullCoding = "";
    for(int i = 0; i < str.size(); i++){
        vs.push_back(convertCharToBinary_8(str[i]));
    }
    for(std::string str : vs){
        //std::cout << str <<"\n";
        fullCoding += str;
    }
    std::cout << fullCoding << "\n";
    return "";
}
int main() {
    
    //galoisField();
    /*galoisField();
    int n = 256;
    std::cout << (n ^ 285) << "\n";
    */

    
    /*std::cout << convertBinStringToInt("00000000") << "\n";
    std::cout << convertBinStringToInt("11111111") << "\n";
    std::cout << convertBinStringToInt("11110000") << "\n";
    std::cout << convertBinStringToInt("00001111") << "\n";
    std::cout << convertBinStringToInt("01000001") << "\n";
    std::cout << convertBinStringToInt("01000001") << "\n";
    */
    TranslateBinaryToFiniteFieldReprentation();
    TransformData("ABCD");
    return 0;
}