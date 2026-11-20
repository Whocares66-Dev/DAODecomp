class Stub {
public:
    void* GetDword_0x4();
};

// Forwards an event and its argument list to the associated handler, when present.
// FUNCTION: 0x00918060
void FUN_00918060(Stub* source, int arg, ...)
{
    void* handler = source->GetDword_0x4();
    if (handler) {
        typedef void (__thiscall *Callback)(void*, int, int, void*);
        ((Callback)(*(void***)handler)[1])(handler, 0x11, arg, &arg + 1);
    }
}
