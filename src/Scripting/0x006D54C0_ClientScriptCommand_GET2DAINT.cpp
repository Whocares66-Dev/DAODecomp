#include <windows.h>

namespace std {
class wstring {
public:
    char pad[28];
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    wstring& operator=(const wstring& s);
};
}

namespace ECBase {
class ECString : public std::wstring {
public:
    ECString Trim(void* chars);
    unsigned int Crc32();
};
}

class String : public ECBase::ECString {
public:
    ECBase::ECString ToLowerAscii();
};

class C2DASource {
public:
    virtual void vslot00();
    virtual void vslot04();
    virtual void vslot08();
    virtual void vslot0C();
    virtual void vslot10();
    virtual void vslot14();
    virtual void vslot18();
    virtual void vslot1C();
    virtual void vslot20();
    virtual void vslot24();
    virtual void GetIntByRowId(int row, unsigned int crc, int* out);
};

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
};

struct Rules {
    char pad[4];
    GdaStore* gdaStore;
};

class CVirtualMachine {
public:
    int StackPopInteger(int* out);
    int StackPopString(std::wstring* out);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_VirtualMachine;
extern Rules* g_rules;
extern char DAT_00adee0c;

class ClientScriptCommand {
public:
    virtual void vslot00();
    virtual void vslot04();
    virtual void vslot08();
    virtual void vslot0C();
    virtual void vslot10();
    virtual void vslot14();
    virtual void vslot18();
    virtual void vslot1C();
    virtual void vslot20();
    virtual void vslot24();
    virtual void vslot28();
    virtual void vslot2C();
    virtual void vslot30();
    virtual void vslot34();
    virtual void vslot38();
    virtual void unk3C(int value);
    int GET2DAINT(int commandId, int argumentCount);
private:
    int unk04[4];
    int unk14;
};

// FUNCTION: 0x006D54C0
int ClientScriptCommand::GET2DAINT(int commandId, int argumentCount)
{
    std::wstring popped;
    int value = 0;
    int id = -1;
    int row;
    if (g_VirtualMachine->StackPopInteger(&id) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopString(&popped) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopInteger(&row) == 0)
        return -0x27f;
    GdaStore* store = g_rules->gdaStore;
    C2DASource* table = store->FindTable(id);
    if (table != 0) {
        table->GetIntByRowId(row, ((String*)&((ECBase::ECString*)&popped)->Trim(&DAT_00adee0c))->ToLowerAscii().Crc32(), &value);
    }
    if (g_VirtualMachine->StackPushInteger(value) == 0)
        return -0x27e;
    return 0;
}

