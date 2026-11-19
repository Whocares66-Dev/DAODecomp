#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring();
    ~wstring();
};
}

class CCArea {
public:
    unsigned char SetMusicVolumeStateByTag(void* tag, int state);
};

class CreatureStandIn {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0A(); virtual void v0B();
    virtual void v0C(); virtual void v0D(); virtual void v0E(); virtual void v0F();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v1A(); virtual void v1B();
    virtual void v1C(); virtual void v1D(); virtual void v1E(); virtual void v1F();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual CCArea* GetArea();
};

class CClientExoApp {
public:
    CreatureStandIn* GetControlledCreature();
};

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
    int StackPopString(std::wstring* value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int SET_MUSIC_VOLUME_STATE_BY_TAG(int, int);
};

// FUNCTION: 0x0065D1B0
int ScriptCommand::SET_MUSIC_VOLUME_STATE_BY_TAG(int, int)
{
    int state;
    std::wstring tag;
    if (g_pVirtualMachine->StackPopString(&tag) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&state) == 0)
        return -639;
    CreatureStandIn* c = g_clientExoApp->GetControlledCreature();
    if (c != 0) {
        CCArea* area = c->GetArea();
        if (area != 0)
            area->SetMusicVolumeStateByTag(&tag, state);
    }
    return 0;
}
