#include <windows.h>
#include "C2DASource.h"  // verified class header (tools/adopt.py)
#include <string.h>
#include <wchar.h>
#include <stdarg.h>
#include <xstring>
#include "ECBase/ECString.h"
// CRules embeds an abbreviated C2DASource declaration.
#define C2DASource CRulesC2DASource
#include "CRules.h"  // verified class header (tools/adopt.py)
#undef C2DASource
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

extern CRules* g_rules;

ECBase::ECString ExpandDesignerTag(const ECBase::ECString& tag);

// Keep the character-search call out of line while inlining the public accessors below.
#pragma inline_depth(0)
__forceinline unsigned FindTagEnd(const ECBase::ECString* s, unsigned i) { return s->find(L'>', i); }

#pragma strict_gs_check(on)
#pragma inline_depth(8)
// FUNCTION: 0x0051F110
void ReplaceDesignerTags(ECBase::ECString* param_1)
{
    ECBase::ECString* s = param_1;
    GdaStore* store = g_rules->gdaStore;
    C2DASource* table = reinterpret_cast<C2DASource*>(store->FindTable(0x8f));
    if (table != 0) {
        ECBase::ECString a;
        ECBase::ECString b;
        // The game returns a signed row count from slot 0x14.
        typedef int (__thiscall *RowCount)(C2DASource*);
        int count = (*reinterpret_cast<RowCount**>(table))[0x14 / sizeof(RowCount)](table);
        for (int i = 0; i < count; ++i) {
            table->GetStringByIndices(i, 1, &a);
            table->GetStringByIndices(i, 2, &b);
            s->ReplaceAll(&a, &b);
        }
    }
    unsigned i = 0;
    if (i < s->size()) {
        do {
            const wchar_t* ch;
            if (i <= s->size()) {
                ch = &(*s)[i];
            } else {
                _ReadWriteBarrier();
                unsigned end = s->size();
                ch = &(*s)[end];
            }
            if (*ch == L'<') {
                unsigned j = FindTagEnd(s, i);
                if (j == (unsigned)-1) break;
                ECBase::ECString tag = s->CheckedSubstring(i, j - i + 1);
                s->replace(i, tag.size(), ExpandDesignerTag(tag));
            }
            ++i;
        } while (i < s->size());
    }
}
