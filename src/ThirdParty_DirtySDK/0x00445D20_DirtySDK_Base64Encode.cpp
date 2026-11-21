namespace DirtySDK {
// FUNCTION: 0x00445D20
void Base64Encode(unsigned int length, const unsigned char* input, char* output) {
    int out = 0, in = 0;
    if ((int)length >= 3) {
        unsigned int count = length / 3;
        length %= 3;
        do {
            output[out] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/"[(((signed char)input[in] >> 2) & 63)];
            output[out+1] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/"[((((signed char)input[in]) & 3) << 4) | (input[in+1] >> 4)];
            output[out+2] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/"[(input[in+1] & 15) << 2 | input[in+2] >> 6];
            output[out+3] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/"[input[in+2] & 63];
            out += 4; in += 3;
        } while (--count);
    }
    switch (length) {
    case 1: {
        output[out] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/"[input[in] >> 2];
        output[out+1] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/"[(input[in] & 3) << 4];
        output[out+2] = '='; output[out+3] = '='; out += 4;
    break; }
    case 2: {
        output[out] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/"[input[in] >> 2];
        output[out+1] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/"[((((signed char)input[in]) & 3) << 4) | (input[in+1] >> 4)];
        output[out+2] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/"[(input[in+1] & 15) << 2];
        output[out+3] = '='; out += 4; break;
    }
    }
    output[out] = 0;
}
}

