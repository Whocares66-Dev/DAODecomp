#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring();
    ~wstring();
};
template<class T>
class vector {
public:
    int pad[4];
    vector(unsigned int count);
    ~vector();
};
}

namespace ECBase {
class ECString {
public:
    void Split(void* delims, void* out);
};
}

class ScriptArray {
public:
    int pad[2];
    ScriptArray(void* stringVector);
    ~ScriptArray();
};

void* operator_new(unsigned int size);
void operator_delete(void* p);

class CVirtualMachine {
public:
    int StackPopString(std::wstring* out);
    int StackPushArray(ScriptArray* p);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int SPLITSTRING(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00672EA0
int ScriptCommand::SPLITSTRING(int, int)
{
    std::wstring s;
    std::vector<int> parts(0);
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return -639;
    ((ECBase::ECString*)&s)->Split((void*)L",", &parts);
    ScriptArray* p = new ScriptArray(new std::vector<void*>(0));
    if (g_pVirtualMachine->StackPushArray(p) == 0)
        return -638;
    if (p != 0) {
        delete p;
    }
    return 0;
}
