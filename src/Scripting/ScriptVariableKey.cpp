#include "../../include/ScriptVariableKey.h"

extern ECBase::ECString g_emptyString;
class Stub { public: void* GetAddress_0xC(); };
void* FUN_004C08D0(void* table, int key);

#include <stddef.h>
namespace {
typedef ScriptVariableKey StdLayoutClass0;
typedef char StdOffset0_table[offsetof(StdLayoutClass0, table) == 0x0 ? 1 : -1];
typedef char StdOffset0_mode[offsetof(StdLayoutClass0, mode) == 0x4 ? 1 : -1];
}

// From src/Scripting/0x004E77E0_ScriptVariableKey_NameEquals_wstring.cpp
// FUNCTION: 0x004E77E0
bool ScriptVariableKey::NameEquals_wstring(ECBase::ECString* other) {
    if (mode == 0 && table == 0)
        return other->operator==(g_emptyString);
    return (table ? table : &ScriptVariableNames::s_instance)->GetEntry(mode)->NameEquals_wstring(other);
}

// From src/Scripting/0x004E8960_ScriptVariableKey_ScriptVariableKey_wstring.cpp
// FUNCTION: 0x004E8960
void* ScriptVariableKey::ScriptVariableKey_wstring(void* table, std::wstring* name_wstring, int mode)
{
    wchar_t* name;
    if (name_wstring->capacity >= 8) {
        name = name_wstring->ptr;
    } else {
        name = name_wstring->buf;
    }
    this->ScriptVariableKey::ScriptVariableKey(table, name, mode);
    return this;
}

// From src/Scripting/0x00702760_ScriptVariableKey_GetName.cpp
// FUNCTION: 0x00702760
std::wstring* ScriptVariableKey::GetName(std::wstring* outWString)
{
    volatile int tmp = 0;
    ScriptVariableNames* names = table ? table : &ScriptVariableNames::s_instance;
    outWString->std::wstring::wstring(names->entries.Get(mode)->GetName());
    return outWString;
}

// From src/Scripting/0x00702930_ScriptVariableKey_GetName.cpp
// FUNCTION: 0x00702930
void* ScriptVariableKey::GetName(std::wstring* outWString) const
{
    int m = this->mode;
    void* t = this->table;
    volatile int tmp = 0;
    void* p = FUN_004C08D0(t != 0 ? t : &ScriptVariableNames::s_instance, m);
    void* src = ((Stub*)p)->GetAddress_0xC();
    outWString->std::wstring::wstring(*(std::wstring*)src);
    return outWString;
}

// From src/Scripting/0x00702970_ScriptVariableKey_operator.cpp
// FUNCTION: 0x00702970
bool ScriptVariableKey::operator==(ScriptVariableKey* other)
{
    if (this->mode == other->mode && this->table == other->table) {
        return true;
    }
    if (this->table != other->table) {
        int m1 = this->mode;
        void* p = this->table;
        if (p == 0) {
            p = &ScriptVariableNames::s_instance;
        }
        int a = *(int*)((char*)FUN_004C08D0(p, m1) + 8);
        int m2 = other->mode;
        void* q = other->table;
        if (q == 0) {
            q = &ScriptVariableNames::s_instance;
        }
        int b = *(int*)((char*)FUN_004C08D0(q, m2) + 8);
        if (a == b) {
            void* p3 = this->table;
            int m3 = this->mode;
            if (p3 == 0) {
                p3 = &ScriptVariableNames::s_instance;
            }
            if (*(int*)((char*)FUN_004C08D0(p3, m3) + 0x28) == 0) {
                void* q3 = other->table;
                int m4 = other->mode;
                if (q3 == 0) {
                    q3 = &ScriptVariableNames::s_instance;
                }
                if (*(int*)((char*)FUN_004C08D0(q3, m4) + 0x28) == 0) {
                    return true;
                }
            }
            return GetName() == other->GetName();
        }
    }
    return false;
}

