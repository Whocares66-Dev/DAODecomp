#include <windows.h>
#include "C2DASource.h"  // verified class header (tools/adopt.py)
#include <string.h>
#include <wchar.h>
#include <stdarg.h>
#include <xstring>
// The original cleanup calls the out-of-line destructor and tracks each unwind state.
#pragma push_macro("throw")
#define throw(...) ; void LegacyDestructorBody() __pragma(pop_macro("throw"))
// Declare the character overload omitted by the wide string specialization.
#pragma push_macro("replace")
#define replace(...) replace(__VA_ARGS__); unsigned find(wchar_t, unsigned) const __pragma(pop_macro("replace"))
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
// CRules embeds an abbreviated C2DASource declaration.
#define C2DASource CRulesC2DASource
#include "CRules.h"  // verified class header (tools/adopt.py)
#undef C2DASource
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

extern CRules* g_rules;

std::wstring ExpandDesignerTag(const std::wstring& tag);

#pragma strict_gs_check(on)
#pragma inline_depth(0)
// FUNCTION: 0x0051F110
void ReplaceDesignerTags(std::wstring* param_1)
{
    std::wstring* s = param_1;
    GdaStore* store = g_rules->gdaStore;
    C2DASource* table = reinterpret_cast<C2DASource*>(store->FindTable(0x8f));
    if (table != 0) {
        std::wstring a;
        std::wstring b;
        // The game returns a signed row count from slot 0x14.
        typedef int (__thiscall *RowCount)(C2DASource*);
        int count = (*reinterpret_cast<RowCount**>(table))[0x14 / sizeof(RowCount)](table);
        for (int i = 0; i < count; ++i) {
            table->GetStringByIndices(i, 1, &a);
            table->GetStringByIndices(i, 2, &b);
            ((ECBase::ECString*)s)->ReplaceAll((ECBase::ECString*)&a, (ECBase::ECString*)&b);
        }
    }
    unsigned i = 0;
    if (i < s->_Mysize) {
        do {
            wchar_t* ch;
            if (i <= s->_Mysize) {
                wchar_t* data = s->_Myres >= 8 ? s->heap : s->buffer;
                ch = &data[i];
            } else {
                _ReadWriteBarrier();
                unsigned end = s->_Mysize;
                wchar_t* data = s->_Myres >= 8 ? s->heap : s->buffer;
                ch = &data[end];
            }
            if (*ch == L'<') {
                unsigned j = s->find(0x3e, i);
                if (j == (unsigned)-1) break;
                std::wstring tag = s->substr((int)i, (int)(j - i + 1));
                s->replace(i, tag._Mysize, ExpandDesignerTag(tag));
            }
            ++i;
        } while (i < s->_Mysize);
    }
}
