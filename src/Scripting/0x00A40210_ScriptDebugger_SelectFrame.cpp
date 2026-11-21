#include <windows.h>

namespace std {
    class wstring {
    public:
        char pad[28];
        wstring();
        wstring(const wchar_t* s);
        wstring(const wstring& o);
        ~wstring();
    };
}

namespace ECBase {
    class ECString {
    public:
        char pad[28];
        char EqualsNoCase(const wchar_t* s, unsigned int n);
    };
}

class CVirtualMachine {
public:
    char pad0[0x1750];
    volatile int returnDepth;
    int unk1754[2];
    int returnAddresses[128];
};

class ScriptDebugger {
public:
    int SelectFrame(int frame, int mode);
    int FindFunction(int offset);
    int FindLine(int offset, int exact);
    void SendSource(std::wstring file, int line);
    void SendCallStack();
    void SendFrameVariables(int frame);

    CVirtualMachine* owner;          // +0x00
    void* programCounter;        // +0x04
    char pad08[0x10 - 0x08];     // +0x08
    int unk10[2];                // +0x10
    int lineCount;               // +0x18
    std::wstring* names;         // +0x1c
    int pad20[6];                // +0x20
    ECBase::ECString* funcs;     // +0x38
    int pad3c[12];               // +0x3c
    int* lines;                  // +0x6c
    int* lineFiles;              // +0x70
    char pad74[8];               // +0x74
    int count;                   // +0x7c
    int* flagsA;                 // +0x80
    char pad84[0xc0 - 0x84];     // +0x84
    int curFrame;                // +0xc0
};

// FUNCTION: 0x00A40210
int ScriptDebugger::SelectFrame(int frame, int mode)
{
    int id;
    int pc;
    int fn;
    CVirtualMachine* machine;
    int limit;
    if (frame == 0) {
        id = *(int*)programCounter;
    } else {
        if (frame < 1 || frame > (limit = (machine = owner)->returnDepth) - 1) {
            return 0;
        }
        int returnDepth = machine->returnDepth;
        id = machine->returnAddresses[returnDepth - frame];
    }
    if (mode != 1 ||
        ((pc = *(int*)programCounter) != -1 && id != -1 &&
         (fn = FindFunction(pc)) != -1 &&
         funcs[fn].EqualsNoCase(L"#", mode) != 1)) {
        int line = FindLine(id, 0);
        int idx = lines[line];
        if (idx < 0 || idx >= lineCount) {
            idx = 0;
        }
        std::wstring name(names[idx]);
        int file = lineFiles[line];
        SendSource(name, file);
        SendCallStack();
        if (mode == 0) {
            for (int i = 0; i < count; ++i) {
                flagsA[i] = 1;
            }
        }
        SendFrameVariables(frame);
        curFrame = frame;
        return 1;
    }
    return 0;
}

