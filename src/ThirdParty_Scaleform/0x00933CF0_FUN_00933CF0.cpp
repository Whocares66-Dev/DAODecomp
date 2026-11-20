// Dispatches event 0x33 through the associated handler when enabled.
// FUNCTION: 0x00933CF0
void __cdecl FUN_00933CF0(int* p, int arg, int value)
{
    int* base = p ? p - 7 : 0;
    int* adjusted = base + 7;
    int* object = adjusted ? adjusted - 7 : 0;
    unsigned char enabled = (unsigned char)((unsigned)object[8] >> 1) & 1;
    if (enabled) {
        int* handler = *(int**)(base[6] + 0x14);
        if (handler) {
            typedef void (__thiscall *Callback)(int*, int, int, int*);
            ((Callback*)*handler)[1](handler, 0x33, arg, &value);
        }
    }
}

