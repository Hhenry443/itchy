#include <iostream>
#include <cstdint>

#define swapEndian16(x) __builtin_bswap16(x)

typedef struct HeaderStruct {
    uint8_t type;
    uint16_t stockLocate;
    uint16_t trackingNumber;
    uint64_t timestamp;
} Header;

uint16_t readNBytes(int n) {
    uint16_t val {0};

    int x = fread(&val, 1, n, stdin);

    if (x < 1) {
        std::cout << "Reading bytes went wrong" << std::endl;
    }
    
    if (n == 2){
        return swapEndian16(val);
    } else {
        return val;
    }
}

Header processHeader() {

}
int main() {
    // Bianry data comes in at the end of the day from a feed of Nasdaq data.
    // The data is just a long stream of length-prefixed messages
    // [len][message] [len][message] [len][message] [len][message] ...
    // The len is 2B long 
    // It is big endian, so we cant just read in N bytes
    auto x = readNBytes(2);
    
    // Now we know that there is X bytes in this sequence, we can read the next X
    std::cout << std::hex << x << std::endl;
    
    auto y = readNBytes(1);

    std::cout << (char)y << std::endl;
    
    // Every mmessage has the same initial 11 bytes following the length
    // After this, they have different data, based on the type of message.
    // For example, the S type message only has 1, an event code
    switch (y) {
        case 0x53:
            std::cout << "S Type Instruction" << std::endl;
            break;
        default:
            std::cout << "Nothing Coded for instruction" << std::endl;
    }

    return 0;
}
