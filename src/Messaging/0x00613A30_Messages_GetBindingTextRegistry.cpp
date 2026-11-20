#include <hash_map>

namespace GUI {
struct SharedMapEntry { int a; int b; int c; };
}

class MessageFactoryRegistry {
public:
    static void* GetBindingTextRegistry();
};

// FUNCTION: 0x00613A30
void* MessageFactoryRegistry::GetBindingTextRegistry()
{
    static stdext::hash_map<unsigned int, GUI::SharedMapEntry> s_registry;
    return &s_registry;
}
