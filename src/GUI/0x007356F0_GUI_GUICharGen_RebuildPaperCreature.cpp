#include "CClientExoApp.h"
#include "GUI/GUIPaperdoll.h"
struct Creature {
    char pad0[0x7b4];
    bool flag7b4;
};


extern CClientExoApp* g_clientExoApp;

namespace GUI { class GUIPaperdoll; bool __fastcall HasSavedPlayerMorph(GUIPaperdoll* p); }

namespace GUI {


class GUICharGen {
public:
    char pad0[0xC0];
    unsigned int id0C0;
    char pad1[0x110 - 0xC4];
    GUIPaperdoll* paperdoll110;
    void RebuildPaperCreature(int arg);
};

}

// FUNCTION: 0x007356F0
void GUI::GUICharGen::RebuildPaperCreature(int arg)
{
    Creature* creature = (Creature *)(g_clientExoApp->GetCreatureById(id0C0));
    if (paperdoll110 != 0 && creature != 0) {
        if (!HasSavedPlayerMorph(paperdoll110)) {
            creature->flag7b4 = false;
            paperdoll110->SetCreature((CCCreature *)(creature), true, true, arg);
        }
    }
}
