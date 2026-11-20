struct Entry { int pad[5]; int key; int pad2[4]; };
struct FUN_009DBEF0_t {
    Entry* entries;
    unsigned count;
    int pad[4];
    unsigned char flag18, flag19;
    void* Find(int key);
    int AddEntry(Entry*);
    void FUN_009DC4E0(int, Entry*);
};
struct FUN_009DC040_Arg { int unk0; int unk4; };
int FUN_009DC040(FUN_009DC040_Arg*, int, int);

// Initializes two flags, then processes an entry when it is not already found.
// FUNCTION: 0x009DC5E0
int FUN_009DBEF0_t::AddEntry(Entry* param)
{
    Entry* entry = param;
    flag18 = 0;
    flag19 = 0;
    if (Find(entry->key) == 0) {
        int temp;
        int value = FUN_009DC040((FUN_009DC040_Arg*)this, (int)&entry->key, (int)&temp);
        FUN_009DC4E0(value, entry);
        return (int)this->entries + value * 0x28;
    }
    return 0;
}
