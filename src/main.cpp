#include <iostream>
#include <cstdint>

#define swapEndian16(x) __builtin_bswap16(x)

uint16_t readNBytes(int n) {
    uint16_t val;

    int x = fread(&val, sizeof val, n, stdin);

    if (x < 1) {
        std::cout << "Reading bytes went wrong" << std::endl;
    }
 
    return swapEndian16(val);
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

    std::cout << std::hex << y << std::endl;

    return 0;
}
