// Candidate for 0x00910540 FUN_00910540
struct Logger {
    virtual void vf0();
    virtual void Log(int level, int msg, void* args);
};
struct Stub {
    Logger* GetDword_0x4();
    bool FUN_00915af0();
};

// Logs a message through the logger of the object if enabled (varargs forwarded).
// FUNCTION: 0x00910540
void FUN_00910540(Stub* s, int msg, ...)
{
    if (s->FUN_00915af0()) {
        Logger* l = s->GetDword_0x4();
        if (l)
            l->Log(0x30, msg, (&msg) + 1);
    }
}
