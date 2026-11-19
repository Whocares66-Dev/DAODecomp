namespace Multithreading {
class Thread {
public:
    virtual unsigned int Slot0();
    virtual unsigned int Run();
    static unsigned int __stdcall ThreadProc(void* thread);
};
}

// FUNCTION: 0x004E6180
unsigned int __stdcall Multithreading::Thread::ThreadProc(void* thread)
{
    Multithreading::Thread* t = (Multithreading::Thread*)thread;
    return t->Run();
}
