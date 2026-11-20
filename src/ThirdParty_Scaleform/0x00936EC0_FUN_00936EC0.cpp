struct Cursor { int current; int unk4; unsigned end; void FUN_00925520(); };
struct Owner { int pad0[2]; Cursor cursor; void FUN_00936EC0(int*); };
// FUNCTION: 0x00936EC0
void Owner::FUN_00936EC0(int* value) {
    cursor.current += 0x10;
    if ((unsigned)cursor.current >= cursor.end)
        cursor.FUN_00925520();
    int* item = (int*)cursor.current;
    if (item) {
        int data = *value;
        *(unsigned char*)item = 4;
        *(int*)((char*)item + 4) = data;
    }
}

