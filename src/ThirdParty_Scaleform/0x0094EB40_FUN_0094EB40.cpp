typedef void (__thiscall *Callback)(void*, int);

// Calls slot 0x60 on each entry with the supplied argument.
// FUNCTION: 0x0094EB40
void __fastcall FUN_0094EB40(void* self, void*, int arg)
{
    unsigned count = *(unsigned*)((char*)self + 0xa84);
    for (unsigned i = 0; i < count; ++i) {
        void* entry = (*(void***)((char*)self + 0xa80))[i];
        (*(Callback**)entry)[24](entry, arg);
    }
}
