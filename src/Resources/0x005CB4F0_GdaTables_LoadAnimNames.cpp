#include <windows.h>
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include "C2DASource.h"  // verified class header (tools/adopt.py)
// CRules.h embeds an older partial table interface.
#define C2DASource CRulesC2DASource
#include "CRules.h"  // verified class header (tools/adopt.py)
#undef C2DASource

class String {
public:
    ECBase::ECString ToLowerAscii();
};

extern CRules* g_rules;
extern unsigned char g_animNamesLoaded;
extern const wchar_t DAT_00adee0c[];

template<class T>
class IdMap {
public:
    unsigned char Insert(unsigned int* key, const T& name);
};

class StringMap {
public:
    unsigned char Insert(const std::wstring& key, const unsigned int& value);
};


class GdaTables {
public:
    static unsigned char LoadAnimNames();
    static IdMap<std::wstring> s_animNameById;
    static StringMap s_animIdByName;
};

// Keep the local string in array storage, as in the original protected frame.
class AnimNameString {
    wchar_t storage[14];
public:
    __forceinline AnimNameString() { ((std::wstring*)storage)->std::basic_string<wchar_t>::basic_string(); }
    __forceinline ~AnimNameString() { ((ECBase::ECString*)storage)->ECBase::ECString::~ECString(); }
};
#pragma inline_depth(0)
// FUNCTION: 0x005CB4F0
unsigned char GdaTables::LoadAnimNames()
{
    if (g_animNamesLoaded == 0) {
        C2DASource* t = reinterpret_cast<C2DASource*>(g_rules->gdaStore->FindTable(0));
        if (t != 0) {
            // The binary returns a signed row count from slot 0x14.
            typedef int (__thiscall *RowCount)(C2DASource*);
            int count = (*reinterpret_cast<RowCount**>(t))[0x14 / sizeof(RowCount)](t);
            int id;
            int col = t->FindColumn(0x7a398af9);
            AnimNameString name;
            for (int row = 0; row < count; ++row) {
                if (t->GetIntByIndices(row, 0, &id)) {
                    if (t->GetStringByIndices(row, col, &name)) {
                        s_animNameById.Insert((unsigned int*)&id, ((ECBase::ECString*)&name)->Trim((void*)DAT_00adee0c));
                        s_animIdByName.Insert(((String*)&((ECBase::ECString*)&name)->Trim((void*)DAT_00adee0c))->ToLowerAscii(), *(unsigned int*)&id);
                    }
                }
            }
            g_animNamesLoaded = 1;
            return 1;
        }
    }
    return 0;
}
