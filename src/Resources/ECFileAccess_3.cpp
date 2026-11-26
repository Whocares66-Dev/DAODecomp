#include <memory>
#include "ECFileAccess/Aliases.h"

namespace ECFileAccess {
class JPGFileAccess {
public:
    static void __stdcall WriteExif(int arg);
    static void __stdcall WriteExifIfAny(int arg);
};
}

// From src/Resources/0x004CA590_ECFileAccess_Aliases_Clear.cpp
// FUNCTION: 0x004CA590
void ECFileAccess::Aliases::Clear()
{
    for (AliasNode* node = head; node != 0; node = head) {
        head = node->next;
        std::auto_ptr<ECFileAccess::AliasNode> guard(node);
    }
    head = 0;
}

// From src/Resources/0x004E2F30_ECFileAccess_JPGFileAccess_WriteExifIfAny.cpp
// FUNCTION: 0x004E2F30
void __stdcall ECFileAccess::JPGFileAccess::WriteExifIfAny(int arg)
{
    if (arg != 0) {
        WriteExif(arg);
    }
}
