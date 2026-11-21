// Candidate for 0x006C6D90 GameModeLoading::AcceptData. Check: python tools/daocheck.py <this file>

namespace std {
class wstring {
public:
    int pad[7];
    wstring& operator=(const wstring& s);
};
}

class ArrivalPoint {
public:
    void* operator=(void* src);
    int pad0[0xa0 / 4];
};

class AcceptDataSource {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual struct AcceptRecord* Query();
};

struct AcceptRecord {
    int pad0;
    unsigned short kind;
    unsigned short pad1;
    unsigned char loadedFromSave;
    std::wstring moduleName;
    int pad2[2];
    ArrivalPoint arrivalPoint;
    int saveSlot;
    int saveKind;
    std::wstring copyToPath;
    std::wstring saveName;
};

struct GameModeLoadingState {
    int pad0[2];
    int saveSlot;
    int saveKind;
    std::wstring copyToPath;
    std::wstring saveName;
    std::wstring moduleName;
    int pad1[1];
    unsigned char loadedFromSave;
};

class GameMode {
public:
    int pad0[0x68 / 4];
    unsigned char disablesSaving;
    unsigned char enablesSaving;
};

class GameModeController {
public:
    int pad0[0x58 / 4];
    GameMode** modes;
    int pad1[(0x8c - 0x5c) / 4];
    int baseMode;
    int pad2[(0xa0 - 0x90) / 4];
    int first;
    int last;
};

class ClientExoApp {
public:
    int pad0[0x114 / 4];
    GameModeController* gameModeController;
};

extern ClientExoApp* g_clientExoApp;

class GameModeLoading {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GameModeLoading();
    virtual bool AcceptData(void* data);
    virtual void Enter();
    virtual void Leave(int arg);
    virtual void Update(float dt);
    virtual void vf24();
    virtual void vf28();
    virtual bool IsFinished();
    virtual bool IsInterruptible();
    virtual unsigned short GetLoadKind();
    virtual bool SetLoadKind(unsigned short kind);

    int pad0[(0x90 - 4) / 4];
    ArrivalPoint arrivalPoint;
    GameModeLoadingState* volatile state;
};

// FUNCTION: 0x006C6D90
bool GameModeLoading::AcceptData(void* data)
{
    AcceptDataSource* src = static_cast<AcceptDataSource*>(data);
    AcceptRecord* r = src->Query();
    if (r == 0) {
        src->Slot0();
        return false;
    }
    unsigned short kind = r->kind;
    if (kind == 3) {
        GameModeController* gmc = g_clientExoApp->gameModeController;
        int count = gmc->first == 0 ? 0 : (gmc->last - gmc->first) >> 4;
        if (count != 0 && r->saveKind != 3) {
            return false;
        }
        if (gmc->modes[gmc->baseMode]->enablesSaving == 0) {
            return false;
        }
    }
    switch (kind) {
    case 2:
    case 8:
        this->SetLoadKind(kind);
        this->state->loadedFromSave = r->loadedFromSave;
        {
            std::wstring* dst = &this->state->moduleName;
            dst->operator=(r->moduleName);
        }
        return true;
    case 4:
    case 5:
    case 7:
        this->SetLoadKind(kind);
        this->arrivalPoint.operator=(&r->arrivalPoint);
        return true;
    case 3:
        this->SetLoadKind(kind);
        this->state->saveSlot = r->saveSlot;
        ((GameModeLoadingState*&)this->state)->saveKind = r->saveKind;
        this->state->copyToPath = r->copyToPath;
        { std::wstring* dst = &this->state->saveName; dst->operator=(r->saveName); }
        return true;
    }
    return false;
}

