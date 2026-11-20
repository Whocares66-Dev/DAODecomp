unsigned __stdcall FUN_0090F100(const unsigned char* text, unsigned length, unsigned initial);

struct FUN_00926EC0_Object {
    int* table;
    int FUN_009247B0(int* entry, int hash);
    int* FUN_00926EC0(int* entry);
};

// Returns the entry following a successful lookup.
// FUNCTION: 0x00926EC0
int* FUN_00926EC0_Object::FUN_00926EC0(int* entry) {
    if (table != 0) {
        unsigned length = *(unsigned*)*entry & 0x7fffffff;
        int* words = (int*)*entry;
        const unsigned char* text = (const unsigned char*)(words + 3);
        unsigned value = FUN_0090F100(text, length, 0x1505);
        int* slots = table;
        int key = slots[1];
        int index = FUN_009247B0(entry, key & value);
        if (index >= 0) {
            int* result = table + (index * 3 + 3);
            if (result != 0)
                return result + 1;
        }
    }
    return 0;
}
