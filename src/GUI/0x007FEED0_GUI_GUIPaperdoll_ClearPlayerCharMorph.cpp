// Candidate for 0x007FEED0 GUI::GUIPaperdoll::ClearPlayerCharMorph.

namespace Gff4 {
struct BlockRef {
    int unk0;
    int unk4;
    int unk8;
    void* GetStructFieldRef(void* outBlockRef, unsigned int fieldId);
    void ResizeList(int value);
};
}

class SaveGame {
public:
    void GetPlayerCharCharStruct(void* outHandle);
};

class CClientExoApp {
public:
    char pad0[0x14C];
    SaveGame* field_0x14C;
};

extern CClientExoApp* g_clientExoApp;

namespace GUI {
class GUIPaperdoll {
public:
    void ClearPlayerCharMorph();
};
}

// FUNCTION: 0x007FEED0
void GUI::GUIPaperdoll::ClearPlayerCharMorph()
{
    Gff4::BlockRef local_18;
    Gff4::BlockRef local_c;
    g_clientExoApp->field_0x14C->GetPlayerCharCharStruct(&local_18);
    if (local_18.unk0 != 0) {
        local_18.GetStructFieldRef(&local_c, 0x4236);
        if (local_c.unk0 != 0) {
            local_c.ResizeList(0);
        }
    }
}
