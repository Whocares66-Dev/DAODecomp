#include <hash_map>

namespace GUI {
struct SharedMapEntry { int a; int b; int c; };
}

class MessageFactoryRegistry {
public:
    static void* Get();
};

// FUNCTION: 0x00489BC0
void* MessageFactoryRegistry::Get()
{
    static stdext::hash_map<unsigned int, GUI::SharedMapEntry> s_instance;
    return &s_instance;
}
