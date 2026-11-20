#include <windows.h>

class GMemory {
public:
    static void __stdcall Free(void* ptr) throw();
};

class GRefCountBaseImpl {
public:
    int unk4;
    int unk8;
    int* unkC;
    virtual ~GRefCountBaseImpl() throw();
};

class GFxFontMapData {
public:
    void FUN_0090DD60() throw();
};

class GFxState : public GRefCountBaseImpl {
public:
    virtual ~GFxState() {}
};

class GFxFontMap : public GFxState {
public:
    int unk10;
    GFxFontMapData* table;
    virtual ~GFxFontMap();
};

// Destructor of GFxFontMap: frees its table, then the GFxState / GRefCountBaseImpl bases.
// FUNCTION: 0x0090E490
GFxFontMap::~GFxFontMap()
{
    GFxFontMapData* t = table;
    if (t != 0) {
        t->FUN_0090DD60();
        GMemory::Free(t);
    }
}
