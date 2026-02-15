#include "../header/Generator.hpp"
#include "../header/LogTables.hpp"

void Generator::CompareStrings(std::string cmp, std::string str){
    std::cout << "\n";
    cmp += "0000000";
    if(cmp == str){
        std::cout << "hetzelfde\n";
    }else{
        std::cout << "niet hetzelfded\n";
    }
        
    for(int i = 0; i < cmp.size(); i++){
        if(cmp[i] != str[i]){
            std::cout << "index: " << i << "\n";
        }
    }
}


int Generator::convertBin8StringToInt(std::string str){
    int ans = 0;
    for (int i = 0; i < 8; i++) {
        ans += (str[i] -'0') ? (1 << (7 - i)) : 0;
    }
    return ans;
}

std::string Generator::convertCharToBinary_8(char c){
    int val = (int)c;
    std::string res = "";
    for(int i = 7; i >= 0; i--){
        res += ((val & (1 << i)) ? '1' : '0');
    }
    return res;
}

std::string Generator::createEncodedMessageWord(std::string message){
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
    for(int i = 0; i < Rest/8; i++){
        std::string HEX;
        if(i % 2 == 0){
            HEX = convertCharToBinary_8((char) 0xEC);
        }else{
            HEX = convertCharToBinary_8((char) 0x11);
        }
        EncodedString+=HEX;
    } 
    return EncodedString;
}


std::vector<std::vector<std::string>> Generator::DividedIntoBlocks(std::string encodedmessage){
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
    return vs;
}

void Generator::multPolynomial(std::vector<int>& vi, int times){
    for(int i = 0; i < times; i++){
        vi.push_back(0);
    }
}

std::vector<int> Generator::multiplyBlock(std::vector<std::string> vs){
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
            
            while(messagePolynomial[0] == 0){
                messagePolynomial.erase(messagePolynomial.begin());
            }
            if(messagePolynomial.size() == 16)
                return messagePolynomial;
            
        }
        std::vector<int> ans;
        for(int i = 0; i < messagePolynomial.size(); i++){
            ans.push_back(messagePolynomial[i]);
        }   
        return messagePolynomial;
}


std::vector<std::vector<int>> Generator::GetECPoly(std::vector<std::vector<std::string>> vs){
    std::vector<int> vi_1 =multiplyBlock(vs[0]);
    std::vector<int> vi_2 =multiplyBlock(vs[1]);
    std::vector<int> vi_3 =multiplyBlock(vs[2]);
    std::vector<int> vi_4 =multiplyBlock(vs[3]);
    std::vector<std::vector<int>> vvi {{vi_1}, {vi_2}, {vi_3}, {vi_4}};    
    return vvi;
}

std::vector<int> Generator::InterLeaveDataAndECC(std::vector<std::vector<std::string>> vs, std::vector<std::vector<int>> vvi){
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
    return Interleave;
}


std::string Generator::FixFinalString(std::string message){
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
Generator::Generator()
{
}
