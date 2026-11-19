namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace SmartData {
class TokenData {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void vf14();
    virtual unsigned GetHash(std::wstring* name);
};

class TokenManager {
public:
    static TokenManager* Get();
    int pad0;
    TokenData TokenManager_data;
    void ClearObject(unsigned int hash);
};
}

class GameMode {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void Release(int flags);
};

void operator_delete(void* p);

class GameModeController {
public:
    char pad0[0x58];
    GameMode** modes;
    void DestroyModes();
};

// FUNCTION: 0x0063FFA0
void GameModeController::DestroyModes() {
    {
        std::wstring name(L"GameModeController");
        SmartData::TokenManager* tm = SmartData::TokenManager::Get();
        unsigned hash = tm->TokenManager_data.GetHash(&name);
        tm->ClearObject(hash);
    }
    int i = 0;
    do {
        if (*(int*)((char*)this->modes + i) != 0) {
            GameMode* p = *(GameMode**)((char*)this->modes + i);
            if (p != 0) {
                p->Release(1);
            }
        }
        i += 4;
    } while (i < 0x34);
    operator_delete(this->modes);
    this->modes = 0;
}
