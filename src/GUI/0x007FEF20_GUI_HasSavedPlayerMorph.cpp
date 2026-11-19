// Candidate for 0x007FEF20 GUI::HasSavedPlayerMorph. Check: python tools/daocheck.py <this file>

class SaveGame {
public:
    void GetPlayerCharCharStruct(void* outHandle);
};

namespace Gff4 {
class BlockRef {
public:
    void* GetStructFieldRef(void* outBlockRef, unsigned int fieldId);
    unsigned int GetListCount();
};
}

struct CClientExoApp {
    char pad0[0x14C];
    SaveGame* saveGame;
};

extern CClientExoApp* g_clientExoApp;

namespace GUI {
// FUNCTION: 0x007FEF20
bool HasSavedPlayerMorph()
{
    int local_18[3];
    int local_c[3];
    g_clientExoApp->saveGame->GetPlayerCharCharStruct(local_18);
    if (local_18[0] == 0) {
        return false;
    }
    reinterpret_cast<Gff4::BlockRef*>(local_18)->GetStructFieldRef(local_c, 0x4236);
    if (local_c[0] == 0) {
        return false;
    }
    unsigned int count = reinterpret_cast<Gff4::BlockRef*>(local_c)->GetListCount();
    return count ? true : false;
}
}
