#include "ECBase/ECString.h"
// Candidate for 0x007BD030 GUI::GUIPaperdoll::RegisterTokens.


namespace Messages {
class SetCameraPresetMessage;
}

namespace SmartData {

class TokenSub {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void Register(ECBase::ECString* name, unsigned hash);
};

class TokenManager {
public:
    static TokenManager* Get();
    void SetObject(unsigned hash, void* obj);
    char pad0[4];
    TokenSub sub;
};

class AttrBase {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void AddMember(unsigned hash, void* attr);
    virtual void s4();
    virtual void SetMemberName(ECBase::ECString* name, unsigned hash);
};

}

class MessageFactoryRegistry {
public:
    static MessageFactoryRegistry* Get();
    template<class T> void RegisterMessageFactory(const ECBase::ECString& name);
};

unsigned int Crc32Wide(void* data, int length);

namespace GUI {
}
#define DAOH_NOUNION
#define DAOH_NOUNION_PAD
#define DAOH_HAS_SmartData_AttrBase
#include <GUI/GUIPaperdoll.h>
namespace GUI {
}

// Names reach these as the caller's temporaries (AGENTS.md's helper-with-literal rule).
template<class O> static __forceinline void RegisterTokenObject(const ECBase::ECString& name, O* object)
{
    SmartData::TokenManager* tm = SmartData::TokenManager::Get();
    unsigned hash = Crc32Wide((void*)name.c_str(), name.size());
    tm->SetObject(hash, object);
    tm->sub.Register((ECBase::ECString*)&name, hash);
}
template<class A> static __forceinline void RegisterNamedMember(A* attr, const ECBase::ECString& name, void* member)
{
    unsigned hash = Crc32Wide((void*)name.c_str(), name.size());
    attr->AddMember(hash, member);
    attr->SetMemberName((ECBase::ECString*)&name, hash);
}
template<class T> static __forceinline void RegisterMessageText(const ECBase::ECString& name)
{
    MessageFactoryRegistry::Get()->RegisterMessageFactory<T>(name);
}

// FUNCTION: 0x007BD030
void GUI::GUIPaperdoll::RegisterTokens()
{
    RegisterTokenObject(L"Paperdoll", this);
    RegisterNamedMember(&attr1c, L"PaperCreature", (char*)this + 0x5c);
    RegisterNamedMember(&attr1c, L"CameraMode", (char*)this + 0x144);
    RegisterNamedMember(&attr1c, L"SeededCharacters", (char*)this + 0x100);
    RegisterNamedMember(&attr1c, L"HasTattoo", (char*)this + 0x154);
    RegisterMessageText<Messages::SetCameraPresetMessage>(L"SetCameraPresetMessage");
}
