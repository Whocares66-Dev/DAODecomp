// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/FeslUnknown_00420960.h"
#include "TransactorImpl.h"
#include <intrin.h>
#include <string.h>

extern Fesl::HandlerKey DAT_00BF17C8;
extern Fesl::HandlerKey DAT_00BF172C;
extern Fesl::HandlerKey DAT_00BF1738;
extern Fesl::HandlerKey DAT_00BF1744;

namespace Fesl
{

// FUNCTION: 0x00420780
bool HandlerKey::Matches(const HandlerKey &other)
{
    if (strcmp(name, other.name) != 0)
        return false;
    if (id)
        return id == other.id;
    return strcmp(qualifier, other.qualifier) == 0;
}

} // namespace Fesl
