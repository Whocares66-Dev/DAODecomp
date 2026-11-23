#define wstring ObserverSDKWString
#include <vector>
#undef wstring
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
#include "SmartData/TokenStringNotifier.h"  // verified class header (tools/adopt.py)
namespace std {
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace SmartData {
class Attribute {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(int flag);
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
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
    virtual void vf21(int flag);
    int pad[3];
    void* Get();
};

class TokenData {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual unsigned GetKey(std::wstring* name);
};

class TokenManager {
public:
    char pad0[4];
    TokenData data;
    void* GetObject(unsigned int key);
    void ClearObject(unsigned int hash);
    static TokenManager* Get();
};
}

namespace Messages {
class Message {
public:
    Message();
    virtual void GetType();
    virtual void Clone();
    virtual void InitType();
    virtual void vf3();
    virtual ~Message();
    virtual void vf5();
    virtual void GetName();
    virtual void vf7();
};

class CloseStoreMessage : public Message {
public:
    CloseStoreMessage() {}
    virtual void GetType();
    virtual void Clone();
    virtual void InitType();
    virtual void GetName();
};



bool Send(void* msg, void* obj);
}

namespace SmartData {

}

namespace GUI {
class GUIScene {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void Close();
};

class GUIStore : public GUIScene {
public:
    char pad0[0xbc];
    SmartData::Attribute attr;
    SmartData::Attribute attr2;
    SmartData::TokenStringNotifier obs0;
    SmartData::TokenStringNotifier obs1;
    virtual void Close();
};
}

// FUNCTION: 0x00729820
void GUI::GUIStore::Close()
{
    GUI::GUIScene::Close();
    {
        std::wstring name(L"Store");
        Messages::CloseStoreMessage msg;
        SmartData::TokenManager* tm = SmartData::TokenManager::Get();
        unsigned key = tm->data.GetKey(&name);
        Messages::Send(&msg, tm->GetObject(key));
    }
    {
        std::wstring name(L"Store");
        SmartData::TokenManager* tm = SmartData::TokenManager::Get();
        unsigned key = tm->data.GetKey(&name);
        tm->ClearObject(key);
    }
    obs0.StopObservingAll();
    void* p = attr.Get();
    if (p != 0) {
        ((SmartData::Attribute*)p)->vf4(1);
    }
    attr.vf21(0);
    obs1.StopObservingAll();
    p = attr2.Get();
    if (p != 0) {
        ((SmartData::Attribute*)p)->vf4(1);
    }
    attr2.vf21(0);
}
