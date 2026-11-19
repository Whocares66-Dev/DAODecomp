namespace std {
struct wstring;
}

template <class T>
class IdMap {
public:
    unsigned char Insert(unsigned int* key, void* name);
};

class StringMap {
public:
    unsigned char Insert(void* key, unsigned int* value);
};

extern IdMap<std::wstring> g_messageNamesById;
extern StringMap g_messageIdsByName;

namespace Messages {
// FUNCTION: 0x00A37E10
void __cdecl RegisterMessageName(int typeId, void* name)
{
    g_messageNamesById.Insert((unsigned int*)&typeId, name);
    g_messageIdsByName.Insert(name, (unsigned int*)&typeId);
}
}
