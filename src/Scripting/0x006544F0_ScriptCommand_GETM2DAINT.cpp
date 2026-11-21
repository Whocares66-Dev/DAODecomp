#include <windows.h>

namespace std {
class wstring {
public:
    wchar_t pad[14];
    wstring();
    wstring(const wstring&);
    ~wstring();
};
}

namespace ECBase { class ECString; }

class String : public std::wstring {
public:
    ECBase::ECString ToLowerAscii();
};

namespace ECBase {
class ECString : public ::String {
public:
    String Trim(void* chars);
    unsigned int Crc32();
};
}

class C2DASource {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void GetIntByRowIndex(int rowIndex, unsigned int key, int* out);
};

class GdaStore {
public:
    C2DASource* FindTable(unsigned int tableId);
    void* FindTableByName(const std::wstring& name);
};

class CRules {
public:
    int unk0;
    GdaStore* gdaStore;
};

class CVirtualMachine {
public:
    int StackPopInteger(int* value);
    int StackPopString(std::wstring* out);
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CRules* g_rules;
extern int DAT_00adee0c;

class ScriptCommand {
public:
    int RANDOM(int, int);
    int SETCONTROLLABLE(int, int);
    int SETROAMRADIUS(int, int);
    int GETITEMMATERIALPROGRESSION(int, int);
    int GETPREVIOUSCOMMAND(int, int);
    int GETBASEITEMTYPE(int, int);
    int GETCURRENTCOMMAND(int, int);
    int CLEARAMBIENTDIALOGS(int, int);
    int GETCOMMANDBYINDEX(int, int);
    int SETWORLDMAPLOCATIONSTATUS(int, int);
    int PLAYOVERLAYANIMATION(int, int);
    int SETEVENTINTEGER(int, int);
    int SETCOMMANDFLOAT(int, int);
    int SETEVENTLOCATION(int, int);
    int SETEVENTSTRING(int, int);
    int SETEVENTRESOURCE(int, int);
    int SETLOCATION(int, int);
    int GETEVENTRESOURCE(int, int);
    int SETABILITYRESULT(int, int);
    int REGISTEREVENTLISTENER(int, int);
    int GETM2DAROWIDFROMROWINDEX(int, int);
    int GETM2DAINT(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x006544F0
int ScriptCommand::GETM2DAINT(int, int argc)
{
    unsigned int tableIdx = -1;
    std::wstring name;
    int rowIdx = 0;
    int out = 0;
    std::wstring name2;
    if (g_pVirtualMachine->StackPopInteger((int*)&tableIdx) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&name) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&rowIdx) == 0)
        return -639;
    if (argc > 3) {
        if (g_pVirtualMachine->StackPopString(&name2) == 0)
            return -639;
    }
    C2DASource* table = 0;
    if (tableIdx != -1) {
        table = g_rules->gdaStore->FindTable(tableIdx);
    } else {
        GdaStore* store = g_rules->gdaStore;
        table = (C2DASource*)store->FindTableByName(name2);
    }
    if (table != 0) {
        table->GetIntByRowIndex(rowIdx, ((ECBase::ECString*)&name)->Trim((void*)&DAT_00adee0c).ToLowerAscii().Crc32(), &out);
    }
    if (g_pVirtualMachine->StackPushInteger(out) == 0)
        return -638;
    return 0;
}
