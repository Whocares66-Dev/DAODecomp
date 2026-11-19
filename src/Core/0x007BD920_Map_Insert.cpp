namespace Multithreading {
struct SynchSafePointer {
    int pad[2];
    SynchSafePointer(void* h);
    void Release();
    ~SynchSafePointer() { Release(); }
};
}

struct Map {
    int unk0;
    unsigned char* FUN_007BD7F0(int* out, unsigned* key);
    unsigned char Insert(unsigned* key, void* handle);
};

struct InsertLocals {
    unsigned key;
    Multithreading::SynchSafePointer sp;
    int out[3];
    InsertLocals(unsigned k, void* h) : key(k), sp(h) {}
};

// FUNCTION: 0x007BD920
unsigned char Map::Insert(unsigned* key, void* handle)
{
    InsertLocals L(*key, handle);
    unsigned char* node = FUN_007BD7F0(L.out, &L.key);
    unsigned char r = node[8];
    return r;
}
