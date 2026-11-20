// Checks a flag and dispatches a notification through the associated interface.
// FUNCTION: 0x009105E0
void FUN_009105E0(char* p, int arg, int extra)
{
    char* base = p ? p - 0x1c : 0;
    char* sub = base + 0x1c;
    char* object = sub ? sub - 0x1c : 0;
    if ((object[0x20] & 1) != 0) {
        void* iface = *(void**)(*(char**)(base + 0x18) + 0x14);
        if (iface) {
            typedef void (__thiscall *Method)(void*, int, int, int*);
            (*(Method**)iface)[1](iface, 0x30, arg, &extra);
        }
    }
}
