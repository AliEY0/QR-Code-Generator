#include <iostream>
#include <cmath>
#include <vector>
#include <random>
#include <iostream>
#include "LogTables.hpp"
#include "Matrix.hpp"
std::vector<int> generatorPolynomial_16 {1, 59, 13, 104, 189, 68, 209, 30, 8, 163, 65, 41, 229, 98, 50, 36, 59};


int convertBin8StringToInt(std::string str){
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

std::string createEncodedMessageWord(std::string message){
    //std::string message = "Hello, world!";
    int messageSize = message.size();
    int numBits = 4;
    std::string EncodedString = "";
    std::string Mode = "0100";
    std::string Terminator = "0000";
    std::string CharacterCount = convertCharToBinary_8((char)messageSize);
    std::cout << messageSize << " size\n";
    EncodedString = Mode + CharacterCount;
    std::vector<std::string> EncodedData;
    for(int i = 0; i < messageSize; i++){
        EncodedData.push_back(convertCharToBinary_8(message[i]));
        EncodedString+=EncodedData[i];
    }
    EncodedString += Terminator;
    int Rest = (36*8) - EncodedString.size();
    int calc = Rest % 8;
    
    for(int i = 0; i < calc; i++){
        EncodedString+="0";
        Rest--;
    }
   

    //std::cout << Rest - calc<< " " << (Rest - calc)/8 << "\n";
    for(int i = 0; i < Rest/8; i++){
        std::string HEX;
        if(i % 2 == 0){
            HEX = convertCharToBinary_8((char) 0xEC);
        }else{
            HEX = convertCharToBinary_8((char) 0x11);
        }
        EncodedString+=HEX;
        //std::cout << HEX << "\n";
    } 
    //std::cout << "---------------\n";
    return EncodedString;
}

std::vector<std::vector<std::string>> DividedIntoBlocks(std::string encodedmessage){
    std::vector<std::vector<std::string>> vs(4);
    int codewords = 0;
    int tel = 0;
    std::string help = "";
    for(int i = 0; i < encodedmessage.size(); i++){
        help+=encodedmessage[i];
        if(help.size() % 8 == 0){
            if(codewords == 9){
                tel++;
                vs[tel].push_back(help);
                codewords = 1;
            }
            else{
                vs[tel].push_back(help);
                codewords += 1;
            }
            help="";
        }
    }


    /*
    for(int i = 0; i < 4; i++){
        std::cout << vs[i].size() << "\n";
        for(int j = 0; j < vs[i].size(); j++){
            std::cout << vs[i][j] << ":"<<(convertBin8StringToInt(vs[i][j])) << " ";
        }
        std::cout << "\n";
    }
    */
    return vs;
}


void multPolynomial(std::vector<int>& vi, int times){
    for(int i = 0; i < times; i++){
        vi.push_back(0);
    }
}


std::vector<int> multiplyBlock(std::vector<std::string> vs){
        std::vector<int> messagePolynomial;
        LogTables log {};
        std::vector<int> ccgeneratorPolynomial_16 {1, 59, 13, 104, 189, 68, 209, 30, 8, 163, 65, 41, 229, 98, 50, 36, 59};
        for(int i = 0; i < vs.size(); i++){
            messagePolynomial.push_back(convertBin8StringToInt(vs[i]));
        }
        multPolynomial(messagePolynomial, 16);
        multPolynomial(ccgeneratorPolynomial_16, 8);

       for (int round = 0; round < 9; round++) {
            std::vector<int> tempGenerator = ccgeneratorPolynomial_16;
            for(int j = 0; j < ccgeneratorPolynomial_16.size() - 8; j++) {
                tempGenerator[j] =((log.AntiLog[tempGenerator[j]] + log.AntiLog[messagePolynomial[0]]) % 255);
                tempGenerator[j] = log.Log[tempGenerator[j]];
            }
            for (int j = 0; j < ccgeneratorPolynomial_16.size(); j++) {
                messagePolynomial[j] = (messagePolynomial[j] ^ tempGenerator[j]);
            }
            messagePolynomial.erase(messagePolynomial.begin());
        }
        std::vector<int> ans;
        for(int i = 0; i < messagePolynomial.size(); i++){
            ans.push_back(messagePolynomial[i]);
        }   
        return ans;
}


std::vector<std::vector<int>> GetECPoly(std::vector<std::vector<std::string>> vs){
    /*
    for(int i = 0; i < vs.size(); i++){
        for(int j = 0; j < vs[i].size(); j++){
            std::cout << convertBin8StringToInt(vs[i][j]) << ", ";
        }
        std::cout << "\n";
    }
    */

    std::vector<int> vi_1 =multiplyBlock(vs[0]);
    
    std::vector<int> vi_2 =multiplyBlock(vs[1]);
    std::vector<int> vi_3 =multiplyBlock(vs[2]);
    std::vector<int> vi_4 =multiplyBlock(vs[3]);
    std::vector<std::vector<int>> vvi {{vi_1}, {vi_2}, {vi_3}, {vi_4}};    
    
    //std::cout << "------------------\n";
    /*
    for(int i = 0; i < vvi.size(); i++){
        for(int j = 0; j < vvi[i].size(); j++){
            std::cout << vvi[i][j] << ", ";
        }
        std::cout << "\n";
    }
    */
    return vvi;
}


std::vector<int> InterLeaveDataAndECC(std::vector<std::vector<std::string>> vs, std::vector<std::vector<int>> vvi){
    std::vector<int> data;
    std::vector<int> dataECC;
    std::vector<int> Interleave;

    for(int i = 0; i < vs[0].size(); i++){
        for(int j = 0; j < 4; j++){
            data.push_back(convertBin8StringToInt(vs[j][i]));
        }
    }
    for(int i = 0; i < vvi[0].size(); i++){
        for(int j = 0; j < 4; j++){
            dataECC.push_back(vvi[j][i]);
        }
    }
    
    for(int x : data) Interleave.push_back(x);
    for(int x : dataECC) Interleave.push_back(x);
    /*
    std::cout << "--------\n";
    for(int x : Interleave){
        std::cout << x << ", ";
    }
    std::cout << "--------\n";
    */
    return Interleave;
}

std::string FixFinalString(std::string message){
    std::string str = "";
    std::string encodedMessage =  createEncodedMessageWord(message);
    std::vector<std::vector<std::string>> encodedDataCodeWords = DividedIntoBlocks(encodedMessage);
    std::vector<int> interleaveData =  InterLeaveDataAndECC(encodedDataCodeWords, GetECPoly(encodedDataCodeWords));

    for(int i = 0; i < interleaveData.size(); i++){
        str += convertCharToBinary_8((char)interleaveData[i]);
    }
    str += "0000000";
    return str;
}

std::string generateRandomString(){
    std::string rndStr = "";
    int maxLength = 5;
    std::vector<char> charSet;
    int asciiA = (int)'A';
    int asciia = (int)'a';
    for(int i = 0; i < 26; i++){
        charSet.push_back((char)(asciiA+i));
        charSet.push_back((char)(asciia+i));
    }
    for(int i = 0; i < 10; i++)
        charSet.push_back((char)(i + '0'));
    
    for(int i = 0; i < maxLength; i++){
        std::random_device seed;
        std::mt19937 gen{seed()}; // seed the generator
        std::uniform_int_distribution<> dist{0, charSet.size() - 1}; // set min and max
        int guess = dist(gen); // generate number
        rndStr+= charSet[guess];
    }

    /*
    for(char c : charSet){
        std::cout << c << ", "; 
    }
    std::cout << "\n";
    std::cout << "Grootte set: " << charSet.size() << "\n";
    std::cout << "Gegenereerde string: " << ("invlvd.be/" + rndStr )<< "\n";
    */
    return rndStr;
}

int main() {
    std::string message = "invlvd.be/h1p3N";
    //std::string message = "https://teams.microsoft.com/";
    //std::string message = "http://involved-it.be/";
    //std::string message = "invlvd.be/" + generateRandomString();
    //std::string message = "youtube.com/watch?v=dQw4w9WgXcQ";
    std::cout << message << " bericht\n";
    if(message.size() <= 34){
        std::string str = FixFinalString(message);
        std::cout << str << "\n";
        std::cout << "\n";
        Matrix qr {str};
    }else{
        std::cout << message.size() << "\n";
        std::cout << "Input is te groot (max 34 characters)";
    }
    /*
    for(int i = 0; i < 100; i++){
        std::cout << generateRandomString() << "\n";
    }
    std::vector<std::vector<int>> mat(33, std::vector<int>(33, 0));

    
    std::string cmp = "01000001111101111100011101010010101101100111011101100110111100001000011101110111010101101110110001000111011100100100001000010001010001111110011011010110111011000000011110010110100101110001000100110011111001110100001011101100101000100110011011100110000100011111001011110110001001101110110011110111000110001000111110101001100111011010110001111111110010100000100100001011010010110100010000001110000000010101100001010011010011011010101010000000011110010101000011001000000101001111111111011011001010011100110001001110010101010010010001111001011011010010010001110100011000010100011100011010101110000011000110011111001111011111111100110100110111001011110011110000111110000101100010101000100011011101010100010100100000011110101010010000110010101001001101101111001000000001111111101111100110000100110111111111";
    cmp += "0000000";

    if(cmp == str){
        std::cout << "hetzelfde\n";
    }else{
        std::cout << "niet hetzelfded\n";
    }
    */
    
    return 0;
}