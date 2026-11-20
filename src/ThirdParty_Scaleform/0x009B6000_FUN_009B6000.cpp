class FUN_00983480_Obj {
public:
    void FUN_00983480(unsigned char* data);
};

class FUN_009B6000_Obj {
public:
    int pad0[13];
    void** entries;
    int count;
    void FUN_009B6000(int index, unsigned char* data);
};

void* __stdcall GMemory_Alloc(unsigned int size);

// FUNCTION: 0x009B6000
void FUN_009B6000_Obj::FUN_009B6000(int index, unsigned char* data)
{
    if (index >= 0 && index < count) {
        if (entries[index] == 0) {
            unsigned char* p = (unsigned char*)GMemory_Alloc(0x10);
            p = p ? (*p = 0, p) : 0;
            entries[index] = p;
        }
        ((FUN_00983480_Obj*)entries[index])->FUN_00983480(data);
    }
}

