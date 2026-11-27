// FLAGS: /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR-

#include "Fesl/FeslUnknown_00427EC0.h"

namespace Fesl {

// FUNCTION: 0x00427EC0
FeslUnknown_00427EC0::FeslUnknown_00427EC0(FeslUnknown_0042F830* owner)
{
    DomainPartition* target = &path;
    target->components[0][0] = 0;
    target->components[1][0] = 0;
    target->components[2][0] = 0;
    target->FUN_00422E30("");
    hub = owner;
    count = 0;
    defaultHost[0] = 0;
    overrideHost[0] = 0;
    overridePort = 0;
    defaultPort = 0;
}

// FUNCTION: 0x00427F60
int FeslUnknown_00427EC0::FUN_00427F60(const char* name, int unused, const char* suffix, int first, int second)
{
    int storage[33];
    char* host = reinterpret_cast<char*>(storage);
    host[0] = 0;
    if (strlen(name) + strlen(suffix) + 13 < 130) {
        strcat(host, name);
        strcat(host, ".fesl");
        if (suffix && *suffix) {
            strcat(host, ".");
            strcat(host, suffix);
        }
        strcat(host, ".ea.com");
        return Lookup(host, first, second);
    }
    return 0;
}

} // namespace Fesl
