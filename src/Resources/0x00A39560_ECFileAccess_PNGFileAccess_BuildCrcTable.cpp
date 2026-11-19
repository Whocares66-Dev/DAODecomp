namespace ECFileAccess {
class PNGFileAccess {
public:
    void BuildCrcTable();
    char pad0[0x48];
    unsigned int crcTable[256];
};
}

// FUNCTION: 0x00A39560
void ECFileAccess::PNGFileAccess::BuildCrcTable() {
    unsigned int n = 0;
    do {
        unsigned int c = n >> 1;
        if (n & 1) {
            c ^= 0xedb88320;
        }
        if (c & 1) {
            c = (c >> 1) ^ 0xedb88320;
        } else {
            c = c >> 1;
        }
        if (c & 1) {
            c = (c >> 1) ^ 0xedb88320;
        } else {
            c = c >> 1;
        }
        if (c & 1) {
            c = (c >> 1) ^ 0xedb88320;
        } else {
            c = c >> 1;
        }
        if (c & 1) {
            c = (c >> 1) ^ 0xedb88320;
        } else {
            c = c >> 1;
        }
        if (c & 1) {
            c = (c >> 1) ^ 0xedb88320;
        } else {
            c = c >> 1;
        }
        if (c & 1) {
            c = (c >> 1) ^ 0xedb88320;
        } else {
            c = c >> 1;
        }
        if (c & 1) {
            c = (c >> 1) ^ 0xedb88320;
        } else {
            c = c >> 1;
        }
        crcTable[n] = c;
        n = n + 1;
    } while ((int)n < 256);
}
