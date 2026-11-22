#include <windows.h>
#include "GUI/RunClientScriptMessage.h"  // verified class header (tools/adopt.py)

// VC8's concrete string storage is needed here; the verified message header
// exposes only an opaque std::wstring declaration.
namespace std {
template<class CharT> class basic_string {
public:
    int pad0;
    int buf[4];
    int len;
    unsigned int cap;
    basic_string(const basic_string& other);
    ~basic_string();
    basic_string& operator=(const basic_string& other);
};
}

unsigned int Crc32Wide(void* data, int length);

namespace Messages {
class MessageFactoryEntry {
public:
    void* (*creator)();
    std::basic_string<wchar_t> name;
    int flag20;
    MessageFactoryEntry(void* (*c)(), const std::wstring& n) : creator(c), name(reinterpret_cast<const std::basic_string<wchar_t>&>(n)), flag20(0) {}
    ~MessageFactoryEntry();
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
    stdext::hash_map<unsigned int, Messages::MessageFactoryEntry> entries;
    template<class T> void RegisterText(const std::wstring& name);
};

// FUNCTION: 0x005261F0
template<> void MessageFactoryRegistry::RegisterText<GUI::RunClientScriptMessage>(const std::wstring& name)
{
    const std::basic_string<wchar_t>& layout = reinterpret_cast<const std::basic_string<wchar_t>&>(name);
    int length = layout.len;
    unsigned int key = Crc32Wide(layout.cap >= 8 ? (void*)layout.buf[0] : (void*)&layout.buf[0], length);
    Messages::MessageFactoryEntry tmp(GUI::RunClientScriptMessage::CreateDefault, name);
    Messages::MessageFactoryEntry* e = entries[&key];
    e->creator = tmp.creator;
    e->name = tmp.name;
    e->flag20 = tmp.flag20;
}
