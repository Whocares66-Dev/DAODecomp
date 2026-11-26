#include "GameModeController.h"
#include "ECBase/ECString.h"

namespace SmartData {
class TokenData {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual void vf10();
    virtual void vf14();
    virtual unsigned GetHash(const ECBase::ECString& name);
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




// The token object of that name is cleared: the name is the caller's temporary.
static __forceinline void ClearToken(const ECBase::ECString& name)
{
    SmartData::TokenManager* tm = SmartData::TokenManager::Get();
    tm->ClearObject(tm->TokenManager_data.GetHash(name));
}

// From src/GameModes/0x0063FF40_GameModeController_StaticClassInfo.cpp
// FUNCTION: 0x0063FF40
DAO_IMPLEMENT_CLASS_INFO(GameModeController, SmartData::SmartObject::StaticClassInfo())

// From src/GameModes/0x0063FFA0_GameModeController_DestroyModes.cpp
// FUNCTION: 0x0063FFA0
void GameModeController::DestroyModes() {
    ClearToken(L"GameModeController");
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
    ::operator delete(this->modes);
    this->modes = 0;
}
