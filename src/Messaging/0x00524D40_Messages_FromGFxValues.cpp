// Candidate for 0x00524D40 Messages::FromGFxValues.

#include "Messages/DataStream.h"
// The GFx header carries its older base declaration; give that base a distinct
// name so both verified headers can be used without redefining DataStream.
#define DataStream GFxValueDataStreamBase
#include "Messages/GFxValueDataStream.h"
#undef DataStream
#include <new>

namespace std {
template<> __declspec(noinline) basic_string<wchar_t>::~basic_string();
}

struct StreamPlacement {};
inline void* operator new(size_t, void* address, StreamPlacement) { return address; }

namespace Messages {

// The original function destroys only the stream base. Keep that lifetime
// behavior while constructing the complete verified stream in aligned storage.
struct StreamStorage {
    union { void* alignment; char bytes[sizeof(GFxValueDataStream)]; };
    __forceinline StreamStorage() { new (bytes, StreamPlacement()) GFxValueDataStream; }
    __forceinline ~StreamStorage() { reinterpret_cast<DataStream*>(bytes)->DataStream::~DataStream(); }
    GFxValueDataStream* get() { return reinterpret_cast<GFxValueDataStream*>(bytes); }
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
    StreamStorage ds;
    ds.get()->SetValues(args, count);
    std::wstring s = EnsureMessageSuffix(name);
    MessageFactory* factory = MessageFactoryRegistry::Get();
    const wchar_t* p = s.c_str();
    unsigned int hash = Crc32Wide((void*)p, s.size());
    Message* msg = (Message*)factory->CreateByHash(hash);
    if (msg != 0) {
        msg->Read(ds.get());
    }
    return msg;
}
}
