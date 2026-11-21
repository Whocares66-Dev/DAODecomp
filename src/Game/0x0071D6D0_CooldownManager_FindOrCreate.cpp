namespace std {
template<class T>
class list {
public:
    list(int);
    ~list();
    __declspec(noalias) void push_back(void* value);
    int pad[4];
};

struct wstring {
    int pad[7];
    wstring(void* source);
};
}

namespace ECBase {
template<class T>
class ECList {
public:
    __declspec(noalias) bool Contains(void* value);
    int pad[4];
};
}

namespace SmartData {
struct NoMemberLookup;
struct InternalStorage;
struct ObserverNotification;
template<class T, class A, class B, class C>
struct Attribute {
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void SetValue(float value);
    int pad[3];
    Attribute(const float& value);
};
}

class CooldownEntry {
public:
    int abilityId;
    std::wstring tag;
    float duration;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> timeLeft;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> fractionLeft;
    CooldownEntry(int id, void* tag, float duration);
};

class CooldownManager {
public:
    void* Find(int ability, void* tag);
    void* FindOrCreate(int ability, void* tag);
};

// FUNCTION: 0x0071D6D0
void* CooldownManager::FindOrCreate(int ability, void* tag)
{
    void* owner = tag;
    void* result = Find(ability, owner);
    void* entry = result;
    tag = result;
    bool missing = (result == 0);
    if (missing) {
        CooldownEntry* __restrict e = new CooldownEntry(ability, owner, 0.0f);
        result = e;
        entry = e;
        e->timeLeft.SetValue(0.0f);
        e->fractionLeft.SetValue(0.0f);
    } else if (((ECBase::ECList<void*>*)this)->Contains(&entry)) {
        return result;
    }
    ((std::list<void*>*)this)->push_back(&entry);
    return result;
}
