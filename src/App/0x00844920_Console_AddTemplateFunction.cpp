// Candidate for 0x00844920 Console::AddTemplateFunction.

namespace Console {
class Console {
public:
    static void* Get();
    bool AddFunction(void* func, void* name);
};

class TemplateConsoleFunc {
public:
    static void* Create(void* name, void* function);
};

class ConsoleFunction {
public:
    virtual void vfunction0();
    virtual void vfunction4();
    virtual void vfunction8(int flag);
};

// FUNCTION: 0x00844920
bool AddTemplateFunction(void* func, void* name)
{
    Console* console = (Console*)Console::Get();
    void* f = TemplateConsoleFunc::Create(name, func);
    bool ok = console->AddFunction(f, name);
    if (!ok && f != 0) {
        ((ConsoleFunction*)f)->vfunction8(1);
    }
    return ok;
}
}
