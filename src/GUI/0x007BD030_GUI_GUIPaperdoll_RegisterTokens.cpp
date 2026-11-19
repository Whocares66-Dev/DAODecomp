// Candidate for 0x007BD030 GUI::GUIPaperdoll::RegisterTokens.

namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    unsigned Size() { return size; }
    unsigned Capacity() { return cap; }
    void* Data() {
        void* d = *(void**)&buf[0];
        if (cap < 8) d = (void*)&buf[0];
        return d;
    }
    int pad0;
    int buf[4];
    unsigned size;
    unsigned cap;
};
}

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
    virtual void Register(std::wstring* name, unsigned hash);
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
    virtual void SetMemberName(std::wstring* name, unsigned hash);
};

}

class MessageFactoryRegistry {
public:
    static MessageFactoryRegistry* Get();
    template<class T> void RegisterMessageFactory(std::wstring& name);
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

// FUNCTION: 0x007BD030
void GUI::GUIPaperdoll::RegisterTokens()
{
    {
        std::wstring s(L"Paperdoll");
        SmartData::TokenManager* tm = SmartData::TokenManager::Get();
        unsigned hash = Crc32Wide(s.Data(), s.Size());
        tm->SetObject(hash, this);
        tm->sub.Register(&s, hash);
    }
    {
        std::wstring s(L"PaperCreature");
        SmartData::AttrBase* attr = &attr1c;
        unsigned hash = Crc32Wide(s.Data(), s.Size());
        attr->AddMember(hash, (char*)this + 0x5c);
        attr->SetMemberName(&s, hash);
    }
    {
        std::wstring s(L"CameraMode");
        unsigned hash = Crc32Wide(s.Data(), s.Size());
        attr1c.AddMember(hash, (char*)this + 0x144);
        attr1c.SetMemberName(&s, hash);
    }
    {
        std::wstring s(L"SeededCharacters");
        unsigned hash = Crc32Wide(s.Data(), s.Size());
        attr1c.AddMember(hash, (char*)this + 0x100);
        attr1c.SetMemberName(&s, hash);
    }
    {
        std::wstring s(L"HasTattoo");
        unsigned hash = Crc32Wide(s.Data(), s.Size());
        attr1c.AddMember(hash, (char*)this + 0x154);
        attr1c.SetMemberName(&s, hash);
    }
    {
        std::wstring s(L"SetCameraPresetMessage");
        MessageFactoryRegistry::Get()->RegisterMessageFactory<Messages::SetCameraPresetMessage>(s);
    }
}
