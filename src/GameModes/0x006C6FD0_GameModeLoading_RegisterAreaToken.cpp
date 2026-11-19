// Candidate for 0x006C6FD0 GameModeLoading::RegisterAreaToken.

namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace SmartData {
class TokenManager {
public:
    static TokenManager* Get();
    void RegisterToken(void* name, void* value);
};
}

class Journal {
public:
    void RebuildPlotGivers();
    void RebuildPlotDestinations();
};

class CClientExoApp {
public:
    Journal* GetJournal();
};

extern CClientExoApp* g_clientExoApp;
void* GetControlledCreature();

class Creature {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void* vfA0();
};

class GameModeLoading {
public:
    void RegisterAreaToken();
};

// FUNCTION: 0x006C6FD0
void GameModeLoading::RegisterAreaToken()
{
    Creature* c = (Creature*)GetControlledCreature();
    if (c != 0) {
        char* area = (char*)c->vfA0();
        if (area != 0) {
            std::wstring name(L"Area");
            SmartData::TokenManager::Get()->RegisterToken(&name, area + 0xd4);
        }
    }
    Journal* j = g_clientExoApp->GetJournal();
    if (j != 0) {
        j->RebuildPlotGivers();
        j->RebuildPlotDestinations();
    }
}
