#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
namespace ECBase {

}

int __cdecl _wcsicmp(const wchar_t* string1, const wchar_t* string2);
int __cdecl _wtoi(const wchar_t* s);

namespace Stub {
class Folded {
public:
    void SetDword_0x24(int value);
};
}

namespace GraphicsStructures {
class MeshXMLBuilder {
public:
    char pad0[8];
    ECBase::ECString name;
    void SetName(const wchar_t* n);
    void ReadAttributes(const wchar_t** attributes);
};
}

// FUNCTION: 0x0057F780
void GraphicsStructures::MeshXMLBuilder::ReadAttributes(const wchar_t** attributes)
{
    int i = 0;
    if (attributes[0] == 0)
        return;
    do {
        if (_wcsicmp(attributes[i], L"Name") == 0)
            SetName(attributes[i + 1]);
        else if (_wcsicmp(attributes[i], L"Version") == 0)
            ((Stub::Folded*)this)->SetDword_0x24(_wtoi(attributes[i + 1]));
        i += 2;
    } while (attributes[i] != 0);
}
