// XORs two converted values and stores the result in the receiver.
struct HashRecord {
    unsigned char unk0;
    unsigned unk4;
    unsigned char pad[3];
    unsigned FUN_00983C00(const int& value);
    void FUN_00983360();
    void FUN_0092FBD0(int* key, HashRecord* other);
};

// FUNCTION: 0x0092FBD0
void HashRecord::FUN_0092FBD0(int* key, HashRecord* other) {
    unsigned a = other->FUN_00983C00(*key);
    a ^= FUN_00983C00(*key);
    if (unk0 >= 5) FUN_00983360();
    unk4 = a;
    unk0 = 4;
}


