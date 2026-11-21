namespace DirtySDK {
__forceinline unsigned char* content(unsigned char* text) {
    if (text && *text == '<') {
        unsigned char ch = '<';
        do {
            if (ch == '>') {
                if (*text) {
                    if (text[-1] == '/') text = 0;
                    else ++text;
                }
                break;
            }
            ch = *++text;
        } while (ch);
    } else text = 0;
    return text;
}
// FUNCTION: 0x00450130
unsigned int XmlContentGetAddress(unsigned char* text, unsigned int fallback) {
    text = content(text);
    if (!text) return fallback;
    unsigned int count = 0, result = 0;
    do {
        unsigned int octet = 0;
        unsigned char ch = *text;
        while (ch >= '0' && ch <= '9') {
            octet = (ch & 15) + octet * 10;
            ch = *++text;
        }
        if (count < 3 && *text != '.') return fallback;
        result = (result << 8) | octet;
        ++count;
        ++text;
    } while (count < 4);
    return result;
}
}
