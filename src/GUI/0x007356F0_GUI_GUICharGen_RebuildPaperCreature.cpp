struct Creature {
    char pad0[0x7b4];
    bool flag7b4;
};

class CClientExoApp {
public:
    Creature* GetCreatureById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

namespace GUI { class GUIPaperdoll; bool __fastcall HasSavedPlayerMorph(GUIPaperdoll* p); }

namespace GUI {

class GUIPaperdoll {
public:
    void SetCreature(Creature* creature, bool a, bool b, int arg);
};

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
    Creature* creature = g_clientExoApp->GetCreatureById(id0C0);
    if (paperdoll110 != 0 && creature != 0) {
        if (!HasSavedPlayerMorph(paperdoll110)) {
            creature->flag7b4 = false;
            paperdoll110->SetCreature(creature, true, true, arg);
        }
    }
}
