// Candidate for 0x004D2320 Messages::FromText.

#include "Messages/InputStringDataStream.h"  // verified class header (tools/adopt.py)
namespace std {
template<> __declspec(noinline) basic_string<wchar_t>::basic_string();
template<> __declspec(noinline) basic_string<wchar_t>::~basic_string();
template<> __declspec(noinline) basic_string<wchar_t>& basic_string<wchar_t>::operator=(const basic_string<wchar_t>&);
}

unsigned int Crc32Wide(void* data, int length);

namespace Messages {
    class Message {
    public:
        virtual void Slot0();
        virtual void Slot1();
        virtual void Slot2();
        virtual void Slot3();
        virtual void Slot4();
        virtual void Slot5(InputStringDataStream* s);
    };

    class MessageFactory {
    public:
        Message* CreateByHash(unsigned int hash);
    };

    std::wstring EnsureMessageSuffix(const std::wstring& in);
    void* FromText(void* text);
}

class MessageFactoryRegistry {
public:
    static Messages::MessageFactory* Get();
};

// FUNCTION: 0x004D2320
void* Messages::FromText(void* text) {
    InputStringDataStream stream;
    stream.SetText(static_cast<const std::wstring*>(text));
    std::wstring name;
    InputStringDataStream* sp = &stream;
    sp->ReadString(&name);
    name = EnsureMessageSuffix(name);
    MessageFactory* factory = MessageFactoryRegistry::Get();
    unsigned int hash = Crc32Wide((void*)name.c_str(), name.size());
    Message* result = factory->CreateByHash(hash);
    if (result != 0) {
        result->Slot5(&stream);
    }
    return result;
}
