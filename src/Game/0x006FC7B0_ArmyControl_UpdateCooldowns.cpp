extern "C" void __cdecl _invalid_parameter_noinfo();
struct Stub {
    char GetByte_0xC();
    void* GetAddress_0xC();
    double GetFloat_0xC();
};
class ArmyInfo;
namespace SmartData {
class NoMemberLookup;
class IndexedPointerMemberLookup;
class InternalStorage;
class ObserverNotification;
template<class T, class Lookup = NoMemberLookup, class Storage = InternalStorage,
         class Notification = ObserverNotification>
class Attribute {
public:
    virtual void* FindMember(unsigned int token);
    virtual ~Attribute();
    virtual int HasMember(unsigned int id);
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
    virtual unsigned int GetMemberId(void* name);
    virtual void* GetMemberName(unsigned int key);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void* text);
    virtual void* GetTextInto(void* outText);
    virtual void* GetText(void* out);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void* other);
    virtual int GetMemberCount();
    virtual void* CreateMemberIterator();
    virtual void vf48();
    virtual void* GetOwner();
    virtual void RefreshData();
    virtual void Set(T value);
    int unk4, unk8;
    T value;
    __declspec(noinline) double GetFloat_0xC() { return value; }
    T Get();
    void* GetAddress_0xC();
    char GetByte_0xC();
};
}
namespace std { class wstring { public: wstring& operator=(const wstring&); int pad[7]; }; }
struct CDataArrays { int pad0[8]; void SetInteger(unsigned a, int b); };
struct CScriptEvent : CDataArrays {
    CScriptEvent();
    int unk20;
    int unk24;
    int pad1[1];
    std::wstring text;
    int pad48[2];
};
struct ArmyInfo {
    char pad[0x5c];
    SmartData::Attribute<int> a5c;
    char pad2[0x9c - 0x5c - sizeof(SmartData::Attribute<int>)];
    float f9c;
    SmartData::Attribute<float> fa0;
    SmartData::Attribute<float> fb0;
    int unkC0;
    int idC4;
    int idC8;
    std::wstring name;
    int unkE0;
};
struct AIMaster { void DeliverNow(int a, int b, int c, CScriptEvent* e); };
namespace std { template<class T> struct vector {
    int pad;
    T* first;
    T* last;
    T* end;
    unsigned size();
}; }
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    __forceinline unsigned count() const { return first == 0 ? 0 : (unsigned)(last-first); }
    __forceinline T& checked(unsigned i) { if (!(i < count())) _invalid_parameter_noinfo(); return first[i]; }
    __forceinline T& operator[](unsigned i) {
        if (i < count()) return checked(i);
        return s_default;
    }
};
}
struct Creature { char pad[4]; SmartData::Attribute<int> id; };
struct CClientExoApp {
    char pad[0xd8];
    SmartData::Attribute<bool> paused;
    char pad2[0x1ac - 0xd8 - sizeof(SmartData::Attribute<bool>)];
    AIMaster* ai;
    Creature* GetControlledCreature();
};
extern CClientExoApp* g_clientExoApp;
struct ArmyControl {
    char pad[0x68];
    SmartData::Attribute<ECBase::ECDynArray<ArmyInfo*>, SmartData::IndexedPointerMemberLookup> armies;
    int UpdateCooldowns(float dt);
};

// FUNCTION: 0x006FC7B0
int ArmyControl::UpdateCooldowns(float dt)
{
    CClientExoApp* app = g_clientExoApp;
    if (!app->paused.GetByte_0xC()) {
        ECBase::ECDynArray<ArmyInfo*>* v = (ECBase::ECDynArray<ArmyInfo*>*)armies.GetAddress_0xC();
        Creature* c = app->GetControlledCreature();
        if (c) {
            for (unsigned i = 0; i < v->size(); ++i) {
                    float t = (*v)[i]->fa0.GetFloat_0xC();
                    if (t > 0.0f) {
                        ArmyInfo* info = (*v)[i];
                        double remaining = (double)t - dt;
                        t = 0.0f < remaining ? remaining : 0.0f;
                        (*v)[i]->fa0.Set(t);
                        (*v)[i]->fb0.Set(t / (*v)[i]->f9c);
                        if (!t) {
                            CScriptEvent* ev = new CScriptEvent;
                            ev->unk24 = c->id.Get();
                            ev->unk20 = (*v)[i]->unkC0;
                            ev->SetInteger(0, (*v)[i]->a5c.Get());
                            if (info->name.pad[5] != 0) ev->text = info->name;
                            g_clientExoApp->ai->DeliverNow(info->idC4, info->idC8, 10, ev);
                        }
                    }
            }
        }
    }
    return 1;
}

