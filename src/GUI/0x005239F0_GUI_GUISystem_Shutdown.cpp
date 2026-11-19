// Candidate for 0x005239F0 GUI::GUISystem::Shutdown. Check: python tools/daocheck.py <this file>

class ECString {
public:
    int pad[7];
};

namespace SmartData {
class TokenSub {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual unsigned int Hash(const ECString* name);
};

class TokenManager {
public:
    int pad0;
    TokenSub sub;
    static TokenManager* Get();
    void ClearObject(unsigned int hash);
};
}

namespace GUI {
class ScaleformManager {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual ~ScaleformManager();
};

class GUIManager {
public:
    static GUIManager* Get();
    bool DestroyInstance();
};

class GUISystem {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void Shutdown();
    int pad0[0x11c / 4];
    ScaleformManager* scaleformManager;
    static ECString s_name;
};
}

// FUNCTION: 0x005239F0
void GUI::GUISystem::Shutdown()
{
    SmartData::TokenManager* tm = SmartData::TokenManager::Get();
    unsigned int hash = tm->sub.Hash(&s_name);
    tm->ClearObject(hash);
    ScaleformManager* m = scaleformManager;
    if (m != 0) {
        delete m;
    }
    scaleformManager = 0;
    GUIManager::Get()->DestroyInstance();
}
