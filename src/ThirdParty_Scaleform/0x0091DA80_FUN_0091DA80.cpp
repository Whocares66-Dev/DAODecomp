#include <windows.h>
struct GRefCountBaseImpl {
    GRefCountBaseImpl();
    virtual ~GRefCountBaseImpl() throw();
    int unk4, unk8, unkC;
};
struct RefData { int unk0, unk4; LONG unk8; };
struct GFxResourceFileInfo : GRefCountBaseImpl {
    int unk10, unk14;
    RefData* unk18;
    GFxResourceFileInfo(const GFxResourceFileInfo& other) : GRefCountBaseImpl() {
        unk18 = other.unk18;
        InterlockedExchangeAdd(&unk18->unk8, 1);
        unk10 = other.unk10;
        unk14 = other.unk14;
    }
    virtual ~GFxResourceFileInfo() throw();
};
int** __fastcall FUN_0090F280(int**) throw();
struct GFxImageFileInfo : GFxResourceFileInfo {
    short unk1C, unk1E;
    int unk20;
    int* unk24;
    GFxImageFileInfo(const GFxImageFileInfo&);
    virtual ~GFxImageFileInfo() throw();
};
// Copies the resource fields and initializes the image-specific shared pointer.
// FUNCTION: 0x0091DA80
GFxImageFileInfo::GFxImageFileInfo(const GFxImageFileInfo& other) : GFxResourceFileInfo(other) {
    FUN_0090F280(&unk24);
    unk1C = other.unk1C;
    unk1E = other.unk1E;
    unk20 = other.unk20;
}
