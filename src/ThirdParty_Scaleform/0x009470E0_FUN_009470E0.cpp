struct Logger {
    virtual void vf0();
    virtual void Log(int level, int msg, void* args);
};
struct GThread {
    bool GetExitFlag() const;
    Logger* GetDword_0x4();
};

// Forwards a message and its arguments through the object at offset 4 when enabled.
// FUNCTION: 0x009470E0
void FUN_009470E0(GThread* thread, int msg, ...)
{
    if (thread->GetExitFlag()) {
        Logger* logger = thread->GetDword_0x4();
        if (logger)
            logger->Log(0x31, msg, (&msg) + 1);
    }
}
