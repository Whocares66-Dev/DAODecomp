struct Cursor {
    unsigned position;
    unsigned unk4;
    void FUN_00925520();
};

struct Owner {
    int pad[2];
    Cursor cursor;
    unsigned limit;
    void FUN_00936FF0(float* value);
};

// FUNCTION: 0x00936FF0
void Owner::FUN_00936FF0(float* value) {
    cursor.position += 0x10;
    if (cursor.position >= limit)
        cursor.FUN_00925520();
    unsigned char* out = (unsigned char*)cursor.position;
    if (out) {
        float f = *value;
        *out = 3;
        *(double*)(out + 4) = (double)f;
    }
}
