// Candidate for 0x004D2320 Messages::FromText.

namespace std {
class wstring {
public:
    int pad0;
    wchar_t buf[8];
    int len;
    unsigned int cap;
    wstring();
    wstring(const wstring& other);
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

unsigned int Crc32Wide(void* data, int length);

class Messages {
public:
    class InputStringDataStream {
    public:
        virtual void Slot0();
        virtual void Slot1();
        virtual void Slot2();
        virtual void Slot3();
        virtual void Slot4();
        virtual void ReadString(std::wstring* out);
        int unk4[0x22];
        InputStringDataStream();
        ~InputStringDataStream();
        void SetText(void* text);
    };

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

    static std::wstring EnsureMessageSuffix(const std::wstring& in);
    static void* FromText(void* text);
};

class MessageFactoryRegistry {
public:
    static Messages::MessageFactory* Get();
};

// FUNCTION: 0x004D2320
void* Messages::FromText(void* text) {
    InputStringDataStream stream;
    stream.SetText(text);
    std::wstring name;
    InputStringDataStream* sp = &stream;
    sp->ReadString(&name);
    name = EnsureMessageSuffix(name);
    MessageFactory* factory = MessageFactoryRegistry::Get();
    unsigned int hash = Crc32Wide(name.cap >= 8 ? *(void**)name.buf : (void*)name.buf, name.len);
    Message* result = factory->CreateByHash(hash);
    if (result != 0) {
        result->Slot5(&stream);
    }
    return result;
}
