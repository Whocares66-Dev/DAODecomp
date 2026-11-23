#include "Messages/InputStringDataStream.h"

namespace std {
template<> __declspec(noinline) basic_string<wchar_t>::basic_string();
template<> __declspec(noinline) basic_string<wchar_t>::~basic_string();
template<> __declspec(noinline) basic_string<wchar_t>& basic_string<wchar_t>::operator=(const basic_string<wchar_t>&);
}

namespace Messages {

struct Message {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Read(InputStringDataStream* ds);
};

class MessageFactory {
public:
    void* CreateByHash(unsigned int hash);
};

MessageFactory* GetBindingTextRegistry();
std::wstring EnsureMessageSuffix(const std::wstring& name);

}

unsigned int Crc32Wide(void* data, int length);

// FUNCTION: 0x007957D0
namespace Messages {
void* FromBindingText(const void* text)
{
    InputStringDataStream ds;
    ds.SetText(static_cast<const std::wstring*>(text));
    std::wstring s;
    DataStream* base = &ds;
    base->ReadString(&s);
    s = EnsureMessageSuffix(s);
    MessageFactory* factory = GetBindingTextRegistry();
    const wchar_t* p = s.c_str();
    unsigned int hash = Crc32Wide((void*)p, s.size());
    Message* msg = (Message*)factory->CreateByHash(hash);
    if (msg != 0) {
        msg->Read(&ds);
    }
    return msg;
}
}
