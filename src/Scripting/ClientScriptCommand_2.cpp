#include "ClientScriptCommand.h"
#include "ECBase/ECString.h"
#include "CVirtualMachine.h"
#include <windows.h>
#include "PlayerSteering.h"  // verified class header (tools/adopt.py)
#include "CRules.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include "ScriptArray.h"  // verified class header (tools/adopt.py)
#include "ScriptStackValue.h"  // verified class header (tools/adopt.py)
#include <math.h>
#include "CVirtualMachineScript.h"  // verified class header (tools/adopt.py)

#define _interlockedbittestandset _intrin_bittestandset
#define _interlockedbittestandreset _intrin_bittestandreset
#undef _interlockedbittestandset
#undef _interlockedbittestandreset

class CCParty;



class CClientExoApp {
public:
    CCParty* GetParty();
    int GetCreatureById(unsigned int id);
    int GetControlledCreatureId();
};
extern CClientExoApp* g_clientExoApp;

namespace SmartData {
class Token {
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
    virtual ECBase::ECString GetText();
};

class TokenManager {
public:
    static TokenManager* Get();
    Token* Find(const ECBase::ECString* key, void* extra);
};
}

// Keep the verified string layout and the game's out-of-line lifetime routines.
class StringTemporary {
    wchar_t storage[sizeof(std::wstring) / sizeof(wchar_t)];
    void FUN_004C0D90();
    void FUN_004C0DB0();
public:
    StringTemporary() { FUN_004C0D90(); }
    ~StringTemporary() { FUN_004C0DB0(); }
};
typedef StringTemporary (ECBase::ECString::*TrimWithGameLifetime)(void*);

extern CRules* g_rules;
extern wchar_t DAT_00adee0c[];



typedef void (__thiscall *GetStringFn)(void* self, int rowId, unsigned int crc, std::wstring* out);

#define _interlockedbittestandset _intrin_bittestandset
#define _interlockedbittestandreset _intrin_bittestandreset
#undef _interlockedbittestandset
#undef _interlockedbittestandreset

namespace Stub {
class Stub {
public:
    void ZeroDwords_0_4_8();
};
}

class CDataArrays {
public:
    char pad0[0x24];
    int kind;
    int GetInteger(unsigned int index);
};

// From src/Scripting/0x006D3C70_ClientScriptCommand_PERFORMWALKTO.cpp
// FUNCTION: 0x006D3C70
int ClientScriptCommand::PERFORMWALKTO(int id, int nArgs)
{
    Math::Vector4f pos;
    float zero = 0.0f;
    pos.x = zero;
    pos.y = zero;
    pos.z = zero;
    if (g_VirtualMachine->StackPopVector((float*)&pos) == 0)
        return -0x27f;
    if (g_clientExoApp->GetParty() != 0) {
        int cid;
        if (g_clientExoApp == 0)
            cid = -1;
        else
            cid = g_clientExoApp->GetControlledCreatureId();
        int creature = g_clientExoApp->GetCreatureById(cid);
        if (creature != 0) {
            PlayerSteering* steer = *(PlayerSteering**)(creature + 0x764);
            if (steer != 0)
                steer->MoveToPoint(&pos, -1);
        }
    }
    return 0;
}

// From src/Scripting/0x006D4770_ClientScriptCommand_GETSTRINGTOKEN.cpp
// FUNCTION: 0x006D4770
int ClientScriptCommand::GETSTRINGTOKEN(int commandId, int argumentCount)
{
    ECBase::ECString popped;
    ECBase::ECString result;
    if (g_VirtualMachine->StackPopString(&popped) == 0)
        return -0x27f;
    SmartData::Token* tok = SmartData::TokenManager::Get()->Find(&popped, 0);
    if (tok != 0)
        result = tok->GetText();
    if (g_VirtualMachine->StackPushString(&result) == 0)
        return -0x27e;
    return 0;
}

// From src/Scripting/0x006D5060_ClientScriptCommand_GETSTRINGLENGTH.cpp
// FUNCTION: 0x006D5060
int ClientScriptCommand::GETSTRINGLENGTH(int commandId, int argumentCount)
{
    ECBase::ECString s;
    if (g_VirtualMachine->StackPopString(&s) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPushInteger(s.size()) == 0)
        return -0x27e;
    return 0;
}

// From src/Scripting/0x006D52F0_ClientScriptCommand_GET2DASTRING.cpp
// FUNCTION: 0x006D52F0
int ClientScriptCommand::GET2DASTRING(int commandId, int argumentCount)
{
    StringTemporary popped;
    StringTemporary result;
    int tableId;
    int rowId;
    tableId = -1;
    if (g_VirtualMachine->StackPopInteger(&tableId) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopString((ECBase::ECString *)(std::wstring*)&popped) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopInteger(&rowId) == 0)
        return -0x27f;
    GdaStore* store = g_rules->gdaStore;
    C2DASource* table = store->FindTable(tableId);
    if (table != 0) {
        table->GetStringByRowId(rowId, ((ECBase::ECString*)&((ECBase::ECString*)&(((ECBase::ECString*)&popped)->*reinterpret_cast<TrimWithGameLifetime>(&ECBase::ECString::Trim))(DAT_00adee0c))->ToLowerAscii())->Crc32(), &result);
    }
    if (g_VirtualMachine->StackPushString((ECBase::ECString *)(std::wstring*)&result) == 0)
        return -0x27e;
    return 0;
}

// From src/Scripting/0x006D58C0_ClientScriptCommand_GETARRAYSIZE.cpp
// FUNCTION: 0x006D58C0
int ClientScriptCommand::GETARRAYSIZE(int commandId, int argumentCount)
{
    int value = 0;
    ScriptStackValue local = (((Stub::Stub*)&local)->ZeroDwords_0_4_8(), local);
    if (g_VirtualMachine->StackPopValue(&local) == 0)
        return -0x27f;
    if ((local.tag == 0x40 || local.tag == 0x41 || local.tag == 0x42 || local.tag == 0x43 ||
         local.tag == 0x50 || local.tag == 0x51 || local.tag == 0x52 || local.tag == 0x53 ||
         local.tag == 0x54 || local.tag == 0x55 || local.tag == 0x56 || local.tag == 0x57 ||
         local.tag == 0x58 || local.tag == 0x59) && local.value != 0)
    {
        value = ((ScriptArray*)local.value)->Size();
    }
    if (g_VirtualMachine->StackPushInteger(value) == 0)
        return -0x27e;
    return 0;
}

// From src/Scripting/0x006D5A40_ClientScriptCommand_SQRT.cpp
// FUNCTION: 0x006D5A40
int ClientScriptCommand::SQRT(int commandId, int argumentCount)
{
    float value;
    if (g_VirtualMachine->StackPopFloat(&value) == 0)
        return -639;
    float result;
    if (value > 0.0f)
        result = (float)sqrt(value);
    else
        result = 0.0f;
    return g_VirtualMachine->StackPushFloat(result) != 0 ? 0 : -638;
}

// From src/Scripting/0x006D76A0_ClientScriptCommand_ISSTRINGEMPTY.cpp
// FUNCTION: 0x006D76A0
int ClientScriptCommand::ISSTRINGEMPTY(int commandId, int argumentCount)
{
    ECBase::ECString s;
    if (g_VirtualMachine->StackPopString(&s) == 0)
        return -0x27f;
    CVirtualMachine* vm = g_VirtualMachine;
    int empty = s.size() == 0;
    if (vm->StackPushInteger(empty) == 0)
        return -0x27e;
    return 0;
}

// From src/Scripting/0x006D7C50_ClientScriptCommand_GETVISUALEFFECTID.cpp
// FUNCTION: 0x006D7C50
int ClientScriptCommand::GETVISUALEFFECTID(int commandId, int argumentCount)
{
    CDataArrays* arr = 0;
    int val = 0;
    if (g_VirtualMachine->StackPopEngineStructure(3, (void **)&arr) == 0)
        return -0x27f;
    if (arr != 0 && arr->kind == 4)
        val = arr->GetInteger(0);
    int r = g_VirtualMachine->StackPushInteger(val);
    return r != 0 ? 0 : -0x27e;
}

// From src/Scripting/0x006D89F0_ClientScriptCommand_FLOATTOSTRING.cpp
// FUNCTION: 0x006D89F0
int ClientScriptCommand::FLOATTOSTRING(int commandId, int argumentCount)
{
    float value = 0.0f;
    ECBase::ECString fmt;
    ECBase::ECString out;
    int width;
    int precision;
    if (g_VirtualMachine->StackPopFloat(&value) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopInteger(&width) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopInteger(&precision) == 0)
        return -0x27f;
    if (width <= 18) {
        if (width < 0) width = 0;
    } else {
        width = 18;
    }
    if (precision <= 9) {
        if (precision < 0) precision = 0;
    } else {
        precision = 9;
    }
    if (width >= 10)
        ECBase::ECString::Format(&fmt, L"%%%2d.%02df", width, precision);
    else
        ECBase::ECString::Format(&fmt, L"%%%1d.%02df", width, precision);
    const wchar_t* format = fmt.c_str();
    ECBase::ECString::Format(&out, (unsigned short*)format, value);
    if (g_VirtualMachine->StackPushString(&out) == 0)
        return -0x27e;
    return 0;
}

// From src/Scripting/0x006D9AC0_ClientScriptCommand_ASSERT.cpp
// FUNCTION: 0x006D9AC0
int ClientScriptCommand::ASSERT(int commandId, int argumentCount)
{
    ECBase::ECString message;
    int line;
    if (g_VirtualMachine->StackPopInteger(&line) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopString(&message) == 0)
        return -0x27f;
    CVirtualMachineScript* script = &g_VirtualMachine->scripts[g_VirtualMachine->nestingLevel];
    ECBase::ECString source(script != 0 ? script->name : ECBase::ECString(L""));
    ECBase::ECString::Format(&message, L"SCRIPT ASSERT (%s.nsc):%s",
                             source.c_str(), message.c_str());
    return 0;
}
