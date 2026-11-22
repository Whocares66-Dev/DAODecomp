#include <intrin.h>
#include "CVirtualMachineCmdImplementer.h"
#pragma intrinsic(_ReadWriteBarrier)

namespace ECMemory { void operator_delete(void* p) throw(); }
extern "C" void* __cdecl memcpy(void*, const void*, unsigned) throw();
namespace std {
class string {
public:
    int pad;
    union { char buf[16]; char* ptr; } data;
    unsigned size, cap;
    ~string() throw() { if (cap >= 16) ECMemory::operator_delete(data.ptr); }
    const char* c_str() const { return cap >= 16 ? data.ptr : data.buf; }
};
class wstring {
public:
    int pad;
    union { wchar_t buf[8]; wchar_t* ptr; } data;
    unsigned size, cap;
    ~wstring();
    wstring& operator=(const wstring&);
    string FUN_004C3AE0();
};
}

class CVirtualMachine {
public:
    char pad0[0x1738];
    int unk1738;
    char pad173C[0x1750 - 0x173c];
    int returnDepth;
    int unk1754[2];
    int returnAddresses[128];
    char pad195C[0x1968 - 0x195c];
    CVirtualMachineCmdImplementer* transport;
};

class ScriptDebugger {
public:
    int FindFunction(int offset);
    int GetFrameLocalsSize(int file, int offset);
    std::wstring FormatFrame(int file, int offset, int slot);
    void SendCallStack();
private:
    CVirtualMachine* owner;
    int* programCounter;
    void* buf08;
    int unk0C;
    char* buf10;
    int unk14[8];
    int funcCount;
    int unk38;
    int* starts;
    int* ends;
};

int ScriptDebugger::FindFunction(int offset)
{
    for (int i = 0; i < funcCount; ++i) {
        if (!(offset < starts[i]) && offset < ends[i]) return i;
    }
    return -1;
}
__forceinline int PreviousFrame(int count) { return --count; }

// FUNCTION: 0x00A3EB50
void ScriptDebugger::SendCallStack()
{
    int seq;
    int index;
    int base;
    seq = 0;
    int pc = *programCounter;
    int fn = FindFunction(pc);
    _ReadWriteBarrier();
    CVirtualMachine* vm = owner;
    base = vm->unk1738;
    int localsSize = GetFrameLocalsSize(fn, pc);
    std::wstring frame = FormatFrame(fn, *programCounter, base);
    base -= localsSize >> 2;
    CVirtualMachine* vm2 = owner;
    index = PreviousFrame(vm2->returnDepth);
    buf10[0] = 'G';
    buf10[1] = '2';
    buf10[2] = 'C';
    buf10[3] = 'e';
    unk14[0] = 4;
    if (index >= 1) {
        do {
            int count = frame.size;
            ++seq;
            buf10[0] = 'G';
            buf10[1] = '2';
            buf10[2] = 'L';
            buf10[3] = 'i';
            buf10[4] = (char)((unsigned)seq >> 24);
            buf10[5] = (char)(seq >> 16);
            buf10[6] = (char)(seq >> 8);
            buf10[7] = (char)seq;
            buf10[8] = 's';
            buf10[9] = (char)((unsigned)count >> 24);
            buf10[10] = (char)(count >> 16);
            buf10[11] = (char)(count >> 8);
            buf10[12] = (char)count;
            memcpy(buf10 + 13, frame.FUN_004C3AE0().c_str(), count);
            buf10[count + 13] = 'e';
            CVirtualMachine* sendOwner = owner;
            unk14[0] = count + 14;
            CVirtualMachineCmdImplementer* transport = sendOwner->transport;
            transport->SendToDebugger(buf10, count + 14);
            CVirtualMachine* nextOwner = owner;
            int nextPC = nextOwner->returnAddresses[index];
            int nextFn = FindFunction(nextPC);
            if (nextFn == -1 || nextPC == -1) break;
            int nextSize = GetFrameLocalsSize(nextFn, nextPC);
            frame = FormatFrame(nextFn, nextPC, base);
            base -= nextSize >> 2;
        } while (--index >= 1);
    }
}
