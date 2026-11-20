namespace DirtySDK {
// FUNCTION: 0x004444A0
unsigned int TagFieldGetAddress(unsigned char* text, unsigned int fallback) {
    unsigned int value = 0;
    if (text == 0) return fallback;
    for (;;) {
        char ch = (char)*text;
        if (ch < '0' || (signed char)*text > '9') {
            if (ch != '.') break;
            value = value << 8;
        } else {
            value = (value & 0xffffff00) | ((ch & 0xf) + (value & 0xff) * 10);
        }
        text++;
    }
    return value;
}
}

