#include <LocString.h>


// FUNCTION: 0x004D1ED0
int LocString::HasText()
{
    if (EnsureResolved()) {
        if (*(int*)((char*)GetText() + 0x14) != 0) {
            return 1;
        }
    }
    return 0;
}
