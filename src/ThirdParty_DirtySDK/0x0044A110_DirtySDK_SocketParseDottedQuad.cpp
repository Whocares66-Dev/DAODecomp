namespace DirtySDK {
// FUNCTION: 0x0044A110
int SocketParseDottedQuad(unsigned char* record, const char* text) {
    for (int i = 0; i < 4;) {
        record[4 + i] = 0;
        while (*text >= '0' && *text <= '9') {
            record[4 + i] = record[4 + i] * 10 + (*text & 0xf);
            text++;
        }
        if (i < 3 && *text != '.') {
            record[5] = 0;
            record[4] = 0;
            record[7] = 0;
            record[6] = 0;
            return -1;
        }
        if (i < 3) {
            i += (*text == '.');
        } else {
            ++i;
        }
        ++text;
    }
    return 0;
}
}
