namespace Gff4 {
struct ValueBlock {
    int pad0[6];
    int base;   // +0x18
};

void* __cdecl ReadStringAt(void* out, void* base, unsigned int offset);

class ValueRef {
public:
    ValueBlock* block;  // +0
    int unk4;           // +4
    unsigned int offset;// +8
    void* ReadString(void* outWString);
};
}

// FUNCTION: 0x00702E30
namespace Gff4 {
void* ValueRef::ReadString(void* outWString) {
    volatile int tmp = 0;
    ReadStringAt(outWString, (char*)block + block->base, offset);
    return outWString;
}
}
