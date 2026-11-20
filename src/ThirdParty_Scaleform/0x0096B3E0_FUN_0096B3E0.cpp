unsigned __stdcall FUN_0090F100(const unsigned char*, unsigned, unsigned);
struct FUN_0096B3E0_Object {
    int* table;
    int FUN_009247B0(int*, unsigned);
    bool FUN_0096B3E0(int*, unsigned*);
};
// Looks up a string and optionally returns its associated value.
// FUNCTION: 0x0096B3E0
bool FUN_0096B3E0_Object::FUN_0096B3E0(int* key, unsigned* out) {
    if (table) {
        unsigned length = *(unsigned*)*key & 0x7fffffff;
        int* words = (int*)*key;
        const unsigned char* text = (const unsigned char*)(words + 3);
        unsigned hash = FUN_0090F100(text, length, 0x1505);
        int* slots = table;
        int bucket = slots[1];
        bucket &= hash;
        int index = FUN_009247B0(key, bucket);
        if (index >= 0) {
            int* entry = table + (index * 3 + 3);
            if (entry) {
                if (out) *out = entry[1];
                return true;
            }
        }
    }
    return false;
}


