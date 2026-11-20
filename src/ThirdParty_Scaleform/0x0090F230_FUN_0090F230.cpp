struct FUN_0090F230_Object {
    unsigned short* data;
    int length;
    void Trim();
};

// Trims trailing null, LF, or CR characters from a UTF-16 buffer.
// FUNCTION: 0x0090F230
void FUN_0090F230_Object::Trim() {
    int i = length;
    if (i > 0 && data[i - 1] == 0)
        --i;
    int index = i - 1;
    if (index < 0)
        return;
    do {
        unsigned short c = data[index];
        if (c != 10 && c != 13)
            break;
        --length;
        data[index] = 0;
        --index;
    } while (index >= 0);
}
