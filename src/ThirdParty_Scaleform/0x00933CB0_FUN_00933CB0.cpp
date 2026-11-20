struct Logger {
    virtual void vf0();
    virtual void Log(int level, int msg, void* args);
};
struct Stub {
    Logger* GetDword_0x4();
};
unsigned int __fastcall FUN_00915B10(const unsigned int* value);

// Forwards a variadic message to the object's logger when enabled.
// FUNCTION: 0x00933CB0
void FUN_00933CB0(Stub* s, int msg, ...)
{
    if ((unsigned char)FUN_00915B10((const unsigned int*)s)) {
        Logger* l = s->GetDword_0x4();
        if (l)
            l->Log(0x33, msg, (&msg) + 1);
    }
}
