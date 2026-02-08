#include <iostream>
#include <cmath>
#include <vector>
#include "LogTables.hpp"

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

        std::cout << messagePolynomial.size() << "-\n";
        for(int i = 0; i < messagePolynomial.size(); i++){
            std::cout << messagePolynomial[i] << ", ";
        }
        std::cout << "\n" << ccgeneratorPolynomial_16.size() << "-\n";
        std::vector<int> alpha = log.TranslateIntToAlpha(messagePolynomial);
        std::cout << alpha.size() << "size\n";
        for(int i = 0; i < alpha.size(); i++){
            std::cout << alpha[i] << ", ";
        }

        std::cout << "\n" << ccgeneratorPolynomial_16.size() << "-\n";


       for (int round = 0; round < 9; round++) {
            std::vector<int> tempGenerator = ccgeneratorPolynomial_16;
            for(int j = 0; j < ccgeneratorPolynomial_16.size() - 8; j++) {
                tempGenerator[j] =((log.AntiLog[tempGenerator[j]] + log.AntiLog[messagePolynomial[0]]) % 255);
                tempGenerator[j] = log.Log[tempGenerator[j]];
                std::cout << tempGenerator[j] << ", ";
            }
            std::cout << "\n";
            for (int j = 0; j < ccgeneratorPolynomial_16.size(); j++) {
                messagePolynomial[j] = (messagePolynomial[j] ^ tempGenerator[j]);
                std::cout << messagePolynomial[j] << ", ";
            }
            std::cout << "\n";
            messagePolynomial.erase(messagePolynomial.begin());
        }
        std::vector<int> ans;
        for(int i = 0; i < messagePolynomial.size(); i++){
            ans.push_back(messagePolynomial[i]);
        }   
        return ans;
}


void GetECPoly(std::vector<std::vector<std::string>> vs){
    /*
    for(int i = 0; i < vs.size(); i++){
        for(int j = 0; j < vs[i].size(); j++){
            std::cout << convertBin8StringToInt(vs[i][j]) << ", ";
        }
        std::cout << "\n";
    }
    */
    std::vector<int> vi_1 =multiplyBlock(vs[0]);
    
    std::cout << "\n";
    for(int i = 0; i < vi_1.size(); i++){
        std::cout << vi_1[i] << ", ";
    }
    std::cout << "\n";

}


int main() {
    LogTables log {};
    std::string message = "https://www.qrcode.com/";
    //createEncodedMessageWord(message);

   

   
    std::vector<std::string> vsGroups(4);



    std::cout << message.size() << "\n";
    std::string encodedMessage =  createEncodedMessageWord(message);
    /*
    std::cout << encodedMessage << "\n";
    std::cout << encodedMessage.size() << "\n";
    std::cout << encodedMessage.size() / 8 << "\n";
    */
    GetECPoly(DividedIntoBlocks(encodedMessage));
    std::cout << encodedMessage << "\n";



    
    return 0;
}