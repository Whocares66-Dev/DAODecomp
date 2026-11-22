#include "ShowItemExamineMessage.h"  // verified class header (tools/adopt.py)

unsigned int Crc32Wide(void* data, int length);

// The verified declaration omits the game's out-of-line copy assignment.
#pragma comment(linker, "/alternatename:?FUN_004C2AB0@FactoryText@Messages@@QAEAAVwstring@std@@ABV34@@Z=??4wstring@std@@QAEAAV01@ABV01@@Z")

namespace Messages {
class FactoryText : public std::wstring {
public:
    FactoryText(const std::wstring& text) : std::wstring(text) {}
    std::wstring& FUN_004C2AB0(const std::wstring&);
    unsigned storageCapacity;
};

class MessageFactoryEntry {
public:
    MessageFactoryEntry(void* c, const std::wstring& t) : create(c), text(t), flags(0) {}
    ~MessageFactoryEntry();
    void* create;
    FactoryText text;
    unsigned flags;
};
}

namespace stdext {
template<class K, class V> class hash_map {
public:
    V* operator[](const K* key);
};
}

class MessageFactoryRegistry {
public:
    template<class T> void RegisterText(const std::wstring& name);
    stdext::hash_map<unsigned int, Messages::MessageFactoryEntry> entries;
};

// FUNCTION: 0x007203A0
template<class T> void MessageFactoryRegistry::RegisterText(const std::wstring& name)
{
    const Messages::FactoryText& value = static_cast<const Messages::FactoryText&>(name);
    int len = value.capacity;
    void* data = (value.storageCapacity >= 8) ? (void*)value.buf[1] : (void*)&value.buf[1];
    unsigned key = Crc32Wide(data, len);
    Messages::MessageFactoryEntry e(T::Create, name);
    Messages::MessageFactoryEntry* dst = entries[&key];
    dst->create = e.create;
    dst->text.FUN_004C2AB0(e.text);
    dst->flags = e.flags;
}

template void MessageFactoryRegistry::RegisterText<ShowItemExamineMessage>(const std::wstring& name);
