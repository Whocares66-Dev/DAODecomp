#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
// These two slots have concrete IAttribute implementations in this binary.
// Retain their header signatures while consuming the legacy pure specifiers.
#define HasMember(...) HasMember(__VA_ARGS__); static const int hasMemberPureSpecifier
#define GetMemberId(...) GetMemberId(__VA_ARGS__); static const int getMemberIdPureSpecifier
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
#undef GetMemberId
#undef HasMember
// Isolate legacy helper declarations from the standard library and MessageObserver.
#define std ObservableStd
#define Observer ObservableObserver
#include "Messages/Observable.h"  // verified class header (tools/adopt.py)
#undef Observer
#undef std
namespace ECBase {
template<class T> class ECHashParams {};
template<class K, class V, class P> class ECHashMap {};
}
namespace SmartData {
class NamedMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
template<class T, class A, class B, class C>
class Attribute : public IAttribute, public Messages::Observable {
public:
    virtual void* FindMember(unsigned int token);
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
    virtual void* GetMemberName(unsigned int key);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void* text);
    virtual void* GetTextInto(void* outText);
    virtual void* GetText(void* out);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void* other);
    virtual void* CreateMemberIterator();
};
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> ObjectAttribute;
class SmartObject : public Messages::MessageObserver, public ObjectAttribute { public: SmartObject(); };
}
class GameMode : public SmartData::SmartObject {};
class IGUISystem : public GameMode {};
namespace GUI {
class DragonAgeGUISystem {
public:
    DragonAgeGUISystem();
    virtual void unk0();
    virtual void unk4();
    virtual void unk8();
    virtual void unkC();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24();
    virtual void unk28();
    virtual void SetGuiVisible(bool visible);
    char pad0[0x240 - 4];
    int field240;
    unsigned char field244;
    char pad1[0x250 - 0x245];
    unsigned char field250;
    char pad2[0x278 - 0x251];
};

class NullGUISystem : public IGUISystem {
public:
    NullGUISystem() {}
    char pad0[0x58 - 0x28];
};
}

class CClientOptions {
public:
    char pad0[0x77c];
};

class CClientExoApp {
public:
    bool SetGUISystem(GUI::DragonAgeGUISystem* sys);
};

class EclipseGame {
public:
    bool IsInputSuspended();
    bool CreateGUISystem();
    char pad0[0x250];
    unsigned char field250;
};

extern CClientOptions* g_ClientOptions;
extern CClientExoApp* g_clientExoApp;
void* operator_new(unsigned int size);

// FUNCTION: 0x004063B0
bool EclipseGame::CreateGUISystem()
{
    if (!IsInputSuspended()) {
        GUI::DragonAgeGUISystem* sys = new GUI::DragonAgeGUISystem();
        char* p = (char*)g_ClientOptions + 0x77c;
        sys->field244 = *(unsigned char*)(p ? p + 0xc : 0);
        sys->field240 = *(int*)((p ? p + 4 : 0) + 4);
        bool r = g_clientExoApp->SetGUISystem(sys);
        if (field250 != 0) {
            sys->SetGuiVisible(false);
        }
        return r;
    }
    GUI::NullGUISystem* n = new GUI::NullGUISystem();
    return g_clientExoApp->SetGUISystem((GUI::DragonAgeGUISystem*)n);
}
