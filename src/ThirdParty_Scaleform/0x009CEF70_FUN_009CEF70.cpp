struct GFxLineStyleData {
    int unk0;
    int unk4;
    int unk8;
    void FUN_009CEB60();
};

struct GFxLineStyle {
    int unk4;
    int unk8;
    GFxLineStyleData* data;
    virtual ~GFxLineStyle();
};

namespace GMemory {
    void __stdcall Free(void* ptr);
}

// FUNCTION: 0x009CEF70
GFxLineStyle::~GFxLineStyle() {
    GFxLineStyleData* ptr = data;
    if (ptr != 0) {
        ptr->FUN_009CEB60();
        GMemory::Free(ptr);
    }
}
