#include <iostream>
#include <cmath>
#include <vector>
#include "LogTables.hpp"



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
    EncodedString = Mode + CharacterCount;
    std::vector<std::string> EncodedData;
    for(int i = 0; i < messageSize; i++){
        EncodedData.push_back(convertCharToBinary_8(message[i]));
        EncodedString+=EncodedData[i];
    }
    EncodedString += Terminator;
    int Rest = (36*8) - EncodedString.size();
    int calc = Rest % 8;
    std::cout << "-- "<< calc << "\n";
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
        std::cout << HEX << "\n";
    } 
    std::cout << "---------------\n";
    return EncodedString;
}

void DividedIntoBlocks(std::string encodedmessage){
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


    for(int i = 0; i < 4; i++){
        std::cout << vs[i].size() << "\n";
    }
}


int main() {
    LogTables log {};
    std::string message = "https://www.qrcode.com/";
    //createEncodedMessageWord(message);

    std::cout << "---------------\n";
    
    std::cout << log.AntiLog[log.Log[75] ^ log.Log[4]] << "\n";
    std::cout << log.AntiLog[log.Log[249] ^ log.Log[79]] << "\n";
    std::cout << log.AntiLog[log.Log[78] ^ log.Log[253]] << "\n";
    std::cout << log.AntiLog[log.Log[6] ^ log.Log[82]] << "\n";


    std::cout << log.Mul(75, 4) << "\n";
    std::cout << log.Mul(249, 79) << "\n";
    std::cout << log.Mul(78, 253) << "\n";
    std::cout << log.Mul(6, 82) << "\n";
    
    //std::vector<int> vals = getGeneratorPoly(16);
    std::vector<std::string> vsGroups(4);

    std::vector<int> generatorPolynomial_16 {1, 59, 13, 104, 189, 68, 209, 30, 8, 163, 65, 41, 229, 98, 50, 36, 59};

    std::cout << message.size() << "\n";
    std::string encodedMessage =  createEncodedMessageWord(message);
    std::cout << encodedMessage << "\n";
    std::cout << encodedMessage.size() << "\n";
    std::cout << encodedMessage.size() / 8 << "\n";
    
    DividedIntoBlocks(encodedMessage);

    return 0;
}