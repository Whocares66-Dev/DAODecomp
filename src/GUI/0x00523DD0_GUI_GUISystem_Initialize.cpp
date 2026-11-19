void* operator_new(unsigned int size);

namespace ECBase {
struct ECString {
    int hdr;
    void* text;
    int pad8[3];
    int len;
    unsigned int cap;
};
}

namespace SmartData {
class TokenRegistry {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void Register(ECBase::ECString* name, unsigned int hash);
};

class TokenManager {
public:
    int pad0;
    TokenRegistry registry;
    static TokenManager* Get();
    void SetObject(unsigned int hash, void* obj);
};
}

namespace GUI {
class ScaleformManager {
public:
    int pad0[0x204 / 4];
    ScaleformManager();
    static __forceinline void* operator new(unsigned int size) { return operator_new(size); }
    void Initialize(void* arg);
};

class GUIManager {
public:
    static GUIManager* Get();
    bool Initialize();
};

class GUISystem {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void* RegisterClass();
    virtual void vf0C();
    virtual void vf10();
    virtual bool Initialize(void* arg);
    static ECBase::ECString s_name;
    int pad0[0x120 / 4 - 1];
    ScaleformManager* scaleformManager;
};
}

class Stub {
public:
    void NoOp();
};

unsigned int Crc32Wide(void* data, int length);
void* operator_new(unsigned int size);

ECBase::ECString GUI::GUISystem::s_name;

// FUNCTION: 0x00523DD0
bool GUI::GUISystem::Initialize(void* arg)
{
    ((Stub*)this)->NoOp();
    this->RegisterClass();
    ScaleformManager* sm = new ScaleformManager();
    scaleformManager = sm;
    sm->Initialize(arg);
    SmartData::TokenManager* tm = SmartData::TokenManager::Get();
    void* data = s_name.text;
    if (s_name.cap < 8) data = (void*)&s_name.text;
    unsigned int hash = Crc32Wide(data, s_name.len);
    tm->SetObject(hash, this);
    tm->registry.Register(&s_name, hash);
    return GUIManager::Get()->Initialize();
}
