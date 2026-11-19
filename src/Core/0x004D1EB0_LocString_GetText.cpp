#define LOCSTRING_GETTEXT_VOID
#include <LocString.h>


// FUNCTION: 0x004D1EB0
void* LocString::GetText()
{
    if (!resolved) {
        Resolve();
    }
    return &text;
}
