#include <windows.h>
#include <string.h>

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
        wstring();
        wstring(const wchar_t* s);
        ~wstring();
        wstring& operator=(const wstring& other);
        string FUN_004C3AE0();
    };
}

__forceinline void PutByte(void* const& buffer, const unsigned char& value, unsigned offset) { ((unsigned char*)buffer)[offset] = value; }

class CVirtualMachineCmdImplementer {
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void slot03();
    virtual void slot04();
    virtual void slot05();
    virtual void slot06();
    virtual void slot07();
    virtual void slot08();
    virtual void slot09();
    virtual void slot0A();
    virtual void slot0B();
    virtual void slot0C();
    virtual void slot0D();
    virtual void slot0E();
    virtual void slot0F();
    virtual void slot10();
    virtual std::wstring GetGameDefinedStructureName(int i);
    virtual std::wstring GetGameDefinedStructureDisplayName(int i);
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual int SendToDebugger(void* buf, int len);
};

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
        std::wstring list = commands->GetGameDefinedStructureName(i);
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
        name = commands->GetGameDefinedStructureDisplayName(i);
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
