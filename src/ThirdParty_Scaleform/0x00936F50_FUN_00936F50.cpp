struct Cursor {
    unsigned char* current;
    int unk4;
    unsigned char* end;
    void FUN_00925520();
};
struct Object936F50 {
    int pad0[2];
    Cursor cursor;
    void FUN_00936F50(const double* value);
};
// FUNCTION: 0x00936F50
void Object936F50::FUN_00936F50(const double* value)
{
    cursor.current += 0x10;
    if (cursor.current >= cursor.end)
        cursor.FUN_00925520();
    unsigned char* item = cursor.current;
    if (item) {
        *(double*)(item + 4) = *value;
        *item = 3;
    }
}
