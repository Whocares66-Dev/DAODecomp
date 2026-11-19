// Candidate for 0x004C0010 ECFileAccess::Aliases::Get.

namespace Stub {
class Services {
public:
    unsigned int GetDword_0x18();
};
}

extern Stub::Services* g_services;

namespace ECFileAccess {
class Aliases {
public:
    static unsigned int Get();
};
}

// FUNCTION: 0x004C0010
unsigned int ECFileAccess::Aliases::Get()
{
    Stub::Services* s = g_services;
    if (s != 0) {
        return s->GetDword_0x18();
    }
    return 0;
}
