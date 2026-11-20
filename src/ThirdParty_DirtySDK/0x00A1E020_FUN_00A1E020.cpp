#include <string.h>
struct Request { int unk0, unk4, unk8; };
typedef int (__cdecl *Callback)(void*, Request*, int);
// Finds an available slot and starts its request through the callback.
// FUNCTION: 0x00A1E020
int FUN_00A1E020(char* context, int value, int* out)
{
    int i = 0;
    char* slot = context + 0x2c;
    do {
        if (!slot[1]) {
            Callback callback = *(Callback*)(context + 4);
            if (callback) {
                Request request; memset(&request, 0, sizeof(request));
                request.unk8 = value;
                request.unk4 = 1;
                int result = callback(context, &request, *(int*)(context + 8));
                *(int*)(slot + 4) = result;
                if (result < 0) return result;
            } else {
                slot[0] = 1;
            }
            slot[1] = 1;
            *out = i;
            return -1;
        }
        ++i;
        slot += 8;
    } while (i < 2);
    return -2;
}

