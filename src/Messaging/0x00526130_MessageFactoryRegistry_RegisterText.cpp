#include "GUI/RunConsoleCommandMessage.h"  // verified class header (tools/adopt.py)
// The verified opaque string declaration has no external assignment member.
// Describe only the thiscall entry point of std::wstring::operator= (0x004c2ab0).
class StringAssignmentABI {
public:
    std::wstring& FUN_004c2ab0(const std::wstring& other);
};

unsigned int Crc32Wide(void* data, int length);

namespace Messages {
class MessageFactoryEntry {
public:
    MessageFactoryEntry(void* c, const std::wstring& n) : create(c), name(n), flag(0) {}
    ~MessageFactoryEntry();
    void* create;
    std::wstring name;
    int stringCapacity; // The registry stores the extended string representation.
    int flag;
};
}

namespace stdext {
template<class K, class V> class hash_map {
public:
    V* operator[](const K* key);
    int pad[4];
};
}

class MessageFactoryRegistry {
public:
    static MessageFactoryRegistry* Get();
    template<class T> void RegisterText(const std::wstring& name);
    stdext::hash_map<unsigned int, Messages::MessageFactoryEntry> entries;
};

// FUNCTION: 0x00526130
template<> void MessageFactoryRegistry::RegisterText<GUI::RunConsoleCommandMessage>(const std::wstring& name)
{
    unsigned len = ((const unsigned*)&name)[5];
    void* data = ((const unsigned*)&name)[6] >= 8 ? *(void* const*)&name.pad[1] : (void*)&name.pad[1];
    unsigned key = Crc32Wide(data, len);
    Messages::MessageFactoryEntry entry(GUI::RunConsoleCommandMessage::CreateDefault, name);
    Messages::MessageFactoryEntry* dst = entries[&key];
    dst->create = entry.create;
    reinterpret_cast<StringAssignmentABI*>(&dst->name)->FUN_004c2ab0(entry.name);
    dst->flag = entry.flag;
}
