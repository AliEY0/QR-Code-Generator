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
    numBits+=CharacterCount.size();
    EncodedString = Mode + CharacterCount;
    std::vector<std::string> EncodedData;
    for(int i = 0; i < messageSize; i++){
        EncodedData.push_back(convertCharToBinary_8(message[i]));
        numBits+=EncodedData[i].size();
        EncodedString+=EncodedData[i];
        //std::cout << message[i] << " " << EncodedData[i] <<"\n";
    }
    
    EncodedString += Terminator;
    std::cout << EncodedString.size() <<"\n";
    int Rest = 224 - EncodedString.size();
    std::cout << Rest << " " << Rest/8 << "\n";
    int calc = Rest % 8;
    for(int i = 0; i < calc; i++){
        EncodedString+="0";
        Rest--;
    }
    std::cout << Rest << " " << Rest/8 << "\n";
    for(int i = 0; i < Rest/8; i++){
        std::string HEX;
        if(i % 2 == 0){
            HEX = convertCharToBinary_8((char) 0xEC);
        }else{
            HEX = convertCharToBinary_8((char) 0x11);
        }
        EncodedString+=HEX;
    }
    std::vector<std::string> MessageStrings;
    std::vector<int> MessageIntValues;
    std::string help = "";
    for(int i = 0; i < EncodedString.size(); i++){
        help+=EncodedString[i];
        if(help.size() % 8 == 0){
            MessageStrings.push_back(help);
            MessageIntValues.push_back(convertBin8StringToInt(help));
            
            help="";
        }
    }


    /*
    std::cout << EncodedString.size() << "\n";
    std::cout << EncodedString.size() / 4 << "\n";
    std::cout << EncodedString << "\n";
    */
    //for(int i = 0; i < Res)
    std::cout << "---------------\n";
    for(int i : MessageIntValues){
        std::cout << i << "\n";
    }
    std::cout << MessageIntValues.size() << "\n";
    return "";
}


int main() {
    LogTables log {};
    //log.printTable(log.Log, 1);
    //log.printTable(log.AntiLog, 0);
    std::string message = "Hello, world!";
    //createEncodedMessageWord(message);

    std::cout << "---------------\n";
  
    

    return 0;
}