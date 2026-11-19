#include <windows.h>

namespace std {
template<class T> class vector {
public:
    int pad[4];
    vector(int alloc = 0);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
class wstring {
public:
    int pad[7];
    wstring();
    wstring& operator=(const wstring& s);
    ~wstring();
};
}

class ScriptCache {
public:
    int pad[11];
    ScriptCache(std::wstring* path);
    ~ScriptCache();
};

class CVirtualMachine;

class CVirtualMachineStack {
public:
    int pad[5];
    CVirtualMachine* owner;
    CVirtualMachineStack() throw();
    ~CVirtualMachineStack() throw();
    void Clear();
};

class CVirtualMachineScript {
public:
    int pad[0x240 / 4];
    CVirtualMachineScript();
    ~CVirtualMachineScript();
};

class CVirtualMachine {
public:
    int pad0;
    std::wstring compiledExtension;
    std::wstring sourceExtension;
    std::wstring debugExtension;
    int returnType;
    int returnValue;
    int instructionCount;
    int nestingLevel;
    CVirtualMachineScript scripts[10];
    int selfValid[10];
    int selfId[10];
    CVirtualMachineStack stack;
    int pad1[(0x1968 - 0x1750) / 4];
    void* implementer;
    int debuggerBreakRequested;
    int pad2;
    ScriptCache* scriptCache;
    std::vector<unsigned char> stringScratch;
    int profiling;
    CVirtualMachine(std::wstring* scriptPath, std::wstring* secondName, std::wstring* thirdName);
    ~CVirtualMachine();
};

// FUNCTION: 0x00A2FF60
CVirtualMachine::CVirtualMachine(std::wstring* scriptPath, std::wstring* secondName, std::wstring* thirdName)
{
    pad0 = 0;
    nestingLevel = -1;
    implementer = 0;
    compiledExtension = *scriptPath;
    sourceExtension = *secondName;
    debugExtension = *thirdName;
    stack.Clear();
    stack.owner = this;
    debuggerBreakRequested = 0;
    profiling = 0;
    scriptCache = new ScriptCache(scriptPath);
}
