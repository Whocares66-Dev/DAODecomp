#include <windows.h>
#include <string.h>
#include "CVirtualMachineCmdImplementer.h"  // verified class header (tools/adopt.py)

namespace ECMemory { void operator_delete(void* p); }
namespace std {
    class string {
    public:
        int unk0;
        union { char data[16]; char* ptr; };
        unsigned int size, capacity;
        ~string() {
            if (capacity >= 16) ECMemory::operator_delete(ptr);
            capacity = 15;
            size = 0;
            data[0] = 0;
        }
        const char* c_str() const { return capacity >= 16 ? ptr : data; }
    };
    class wstring {
    public:
        char pad0[0x14];
        unsigned int size;
        char pad1[4];
        __forceinline wstring(CVirtualMachineCmdImplementer* commands, int type) {
            commands->GetGameDefinedStructureName(this, type);
        }
        __forceinline wstring(CVirtualMachineCmdImplementer* commands, int type, wstring*& result) {
            result = static_cast<wstring*>(commands->GetGameDefinedStructureDisplayName(this, type));
        }
        wstring();
        wstring(const wchar_t* s);
        ~wstring();
        wstring& operator=(const wstring& other);
        string FUN_004C3AE0();
    };
}

__forceinline void PutByte(void* const& buffer, const unsigned char& value, unsigned offset) { ((unsigned char*)buffer)[offset] = value; }

class CVirtualMachine {
public:
    char pad0[0x1968];
    CVirtualMachineCmdImplementer* implementer;
};

class ScriptDebugger {
public:
    void SendStringLists();
private:
    CVirtualMachine* owner;
    int unk04;
    void* buf08;
    int unk0C;
    void* buf10;
    int sendLen;
};

// FUNCTION: 0x00A3FC30
void ScriptDebugger::SendStringLists()
{
    for (int i = 0; i < 10; ++i) {
        CVirtualMachine* listOwner = owner;
        CVirtualMachineCmdImplementer* commands = listOwner->implementer;
        std::wstring list(commands, i);
        int count = (int)list.size;
        if (count > 0) {
            ((unsigned char*)buf10)[0] = 'G';
            ((unsigned char*)buf10)[1] = '1';
            ((unsigned char*)buf10)[2] = 'K';
            ((unsigned char*)buf10)[3] = 's';
            ((unsigned char*)buf10)[4] = (unsigned char)((unsigned int)count >> 24);
            ((unsigned char*)buf10)[5] = (unsigned char)(count >> 16);
            ((unsigned char*)buf10)[6] = (unsigned char)(count >> 8);
            ((unsigned char*)buf10)[7] = (unsigned char)count;
            memcpy((unsigned char*)buf10 + 8, list.FUN_004C3AE0().c_str(), count);
            PutByte(buf10, 'e', count + 8);
            CVirtualMachine* vm = owner;
            sendLen = count + 9;
            vm->implementer->SendToDebugger(buf10, sendLen);
        }
    }
    std::wstring name;
    for (int i = 0; i < 8; ++i) {
        CVirtualMachine* listOwner = owner;
        CVirtualMachineCmdImplementer* commands = listOwner->implementer;
        {
            std::wstring* result;
            std::wstring displayName(commands, i, result);
            name = *result;
        }
        int count = (int)name.size;
        ((unsigned char*)buf10)[0] = 'G';
        if (i == 0) { ((unsigned char*)buf10)[1] = '2'; ((unsigned char*)buf10)[2] = 'T'; }
        else if (i == 1) { ((unsigned char*)buf10)[1] = '3'; ((unsigned char*)buf10)[2] = 'T'; }
        else if (i == 2) { ((unsigned char*)buf10)[1] = '3'; ((unsigned char*)buf10)[2] = 'O'; }
        else if (i == 3) { ((unsigned char*)buf10)[1] = '3'; ((unsigned char*)buf10)[2] = 'V'; }
        else if (i == 4) { ((unsigned char*)buf10)[1] = '4'; ((unsigned char*)buf10)[2] = 'E'; }
        else if (i == 5) { ((unsigned char*)buf10)[1] = '4'; ((unsigned char*)buf10)[2] = 'O'; }
        else if (i == 6) { ((unsigned char*)buf10)[1] = '4'; ((unsigned char*)buf10)[2] = 'I'; }
        else { ((unsigned char*)buf10)[1] = '4'; ((unsigned char*)buf10)[2] = 'G'; }
        ((unsigned char*)buf10)[3] = 's';
        ((unsigned char*)buf10)[4] = (unsigned char)((unsigned int)count >> 24);
        ((unsigned char*)buf10)[5] = (unsigned char)(count >> 16);
        ((unsigned char*)buf10)[6] = (unsigned char)(count >> 8);
        ((unsigned char*)buf10)[7] = (unsigned char)count;
        memcpy((unsigned char*)buf10 + 8, name.FUN_004C3AE0().c_str(), count);
        PutByte(buf10, 'e', count + 8);
        sendLen = count + 9;
        owner->implementer->SendToDebugger(buf10, count + 9);
    }
}
