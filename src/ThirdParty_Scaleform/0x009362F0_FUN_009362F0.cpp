struct FUN_009362F0_State {
    void* data;
    unsigned int unk4;
    unsigned int unk8;
    void Clear();
};
namespace GMemory { void __stdcall Free(void* ptr); }

// Clears the buffer when its packed state permits release.
// FUNCTION: 0x009362F0
void FUN_009362F0_State::Clear() {
    unsigned int state = unk8;
    unsigned int flags = state >> 30;
    unk4 = 0;
    if (!flags || (!((unsigned char)(flags >> 1) & 1) || !((state & 0x3fffffff) > 0)) && !(flags & 1)) {
        unk8 = state & 0xc0000000;
        if (data) GMemory::Free(data);
        data = 0;
    }
}


