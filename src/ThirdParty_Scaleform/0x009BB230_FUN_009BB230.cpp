struct Node { unsigned unk0; unsigned unk4; };
struct Table {
    Node* unk0;
    int FUN_009BB150(void* data, unsigned key);
    int FUN_009BB230(void* data);
};
unsigned __stdcall FUN_0090F100(const unsigned char* text, unsigned length, unsigned initial);
struct HashInput { const unsigned char* text; unsigned length; };
__forceinline HashInput GetInput(unsigned* entry) { HashInput r; r.length = *entry & 0x7fffffff; r.text = (const unsigned char*)(entry+3); return r; }
// Looks up a record by hashing its string and returns its value.
// FUNCTION: 0x009BB230
int Table::FUN_009BB230(void* data) {
    if (unk0 != 0) {
        unsigned* entry = *(unsigned**)data;
        HashInput input = GetInput(entry);
        unsigned hash = FUN_0090F100(input.text, input.length, 0x1505);
        unsigned mask = unk0->unk4;
        int index = FUN_009BB150(data, mask & hash);
        if (index >= 0) {
            int result = index * 16 + 12 + (int)unk0;
            if (result != 0)
                return result + 4;
        }
    }
    return 0;
}

