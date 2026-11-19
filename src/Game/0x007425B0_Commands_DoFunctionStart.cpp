#include <new>

class CDataArrays {
public:
    int pad0[8];
    CDataArrays(void* other);
};

class CCObject {
public:
    void AddSubAction(int a, void* b, int front, unsigned char c, int d);
};

class Commands {
public:
    int DoFunctionStart(void* command, void* object);
};

static __forceinline void* CommandSource(void* command)
{
    return *(void**)((char*)command + 4);
}

// FUNCTION: 0x007425B0
int Commands::DoFunctionStart(void* command, void* object)
{
    void* pv = 0;
    if (object != 0) {
        pv = new CDataArrays(CommandSource(command));
        ((CCObject*)object)->AddSubAction(0x1d, pv, 0, 0, 0);
    }
    return 1;
}
