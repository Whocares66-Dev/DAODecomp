namespace std {
template<class C> struct char_traits {};
template<class C> struct allocator {};
struct ios_base_ { int x[4]; };
template<class C, class T, class A> struct basic_stringstream : virtual ios_base_ {
    basic_stringstream(int mode);
    ~basic_stringstream();
};
class wstring {
public:
    int unk0;
    union {
        wchar_t buf[8];
        wchar_t* ptr;
    } u;
    unsigned int size;
    unsigned int res;
    wstring();
    ~wstring();
    wstring& operator=(const wstring& other);
};
}

namespace Messages {

class DataStream {
public:
    DataStream() {}
    virtual ~DataStream();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void ReadString(std::wstring* out);
};

class InputStringDataStream : public DataStream {
public:
    InputStringDataStream();
    virtual ~InputStringDataStream();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void ReadString(std::wstring* out);
    void SetText(const void* text);
    std::basic_stringstream<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t> > InputStringDataStream_data;
    int pad0[0x1d];
};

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
    ds.SetText(text);
    std::wstring s;
    DataStream* base = &ds;
    base->ReadString(&s);
    s = EnsureMessageSuffix(s);
    MessageFactory* factory = GetBindingTextRegistry();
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
