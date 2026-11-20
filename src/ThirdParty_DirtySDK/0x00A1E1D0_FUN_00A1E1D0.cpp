#include <stddef.h>
namespace DirtySDK { char* ds_strnzcpy(char*, const char*, size_t); }
// Masks non-space characters or copies the stored text.
// FUNCTION: 0x00A1E1D0
void FUN_00A1E1D0(char* object, int mode, char* text)
{
    if (mode == 1) {
        while (*text) {
            *text = *text == ' ' ? ' ' : '*';
            ++text;
        }
    } else if (mode == 2) {
        if (!object[12]) DirtySDK::ds_strnzcpy(text, "@/&!", 5);
        else DirtySDK::ds_strnzcpy(text, object + 12, 32);
    }
}
