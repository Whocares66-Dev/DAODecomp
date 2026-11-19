// Candidate for 0x00524D40 Messages::FromGFxValues.

namespace std {
class wstring {
public:
    int unk0;
    union {
        wchar_t buf[8];
        wchar_t* ptr;
    } u;
    unsigned int size;
    unsigned int res;
    ~wstring();
};
}

namespace Messages {

class DataStream {
public:
    int pad0[4];
    ~DataStream();
};

class GFxValueDataStream : public DataStream {
public:
    GFxValueDataStream();
    void SetValues(void* values, unsigned int count);
};

struct Message {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Read(GFxValueDataStream* ds);
};

class MessageFactory {
public:
    void* CreateByHash(unsigned int hash);
};

class MessageFactoryRegistry {
public:
    static MessageFactory* Get();
};

std::wstring EnsureMessageSuffix(void* name);

}

unsigned int Crc32Wide(void* data, int length);

// FUNCTION: 0x00524D40
namespace Messages {
void* FromGFxValues(void* name, void* args, unsigned int count)
{
    GFxValueDataStream ds;
    ds.SetValues(args, count);
    std::wstring s = EnsureMessageSuffix(name);
    MessageFactory* factory = MessageFactoryRegistry::Get();
    wchar_t* p = s.u.ptr;
    if (s.res < 8) {
        p = s.u.buf;
    }
    unsigned int hash = Crc32Wide(p, s.size);
    Message* msg = (Message*)factory->CreateByHash(hash);
    if (msg != 0) {
        msg->Read(&ds);
    }
    return msg;
}
}
