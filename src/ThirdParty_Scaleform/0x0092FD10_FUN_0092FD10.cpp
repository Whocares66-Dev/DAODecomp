struct FUN_009804B0 {
    int unk0[30];
    int unk78;
    int unk7C[139];
    int unk2A8;
    int* GetThing(char* key);
};

struct FUN_0092A6A0Owner {
    int unk0[30];
    FUN_009804B0* unk78;
    int* Attach(int* out, char* key);
};

// FUNCTION: 0x0092FD10
int* FUN_0092A6A0Owner::Attach(int* out, char* key) {
    FUN_009804B0* p = unk78; int* result = ((FUN_009804B0*)((char*)p + 0x23c))->GetThing(key);
    ++result[3];
    *out = (int)result;
    return out;
}




