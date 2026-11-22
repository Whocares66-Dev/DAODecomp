// Candidate for 0x0061FBA0 DateTimeLocalization::ReadColumnForTag.

// CRules carries an older, shorter declaration of C2DASource.
#define C2DASource CRulesC2DASource
#include "CRules.h"  // verified class header (tools/adopt.py)
#undef C2DASource
#include "C2DASource.h"  // verified class header (tools/adopt.py)
// Preserve the original potentially throwing string cleanup and its EH state stores.
#define throw(...)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#undef throw

extern CRules* g_rules;

class DateTimeLocalization {
public:
    static bool ReadColumnForTag(void* tag, unsigned int columnHash, void* outString);
};

#pragma inline_depth(0)
#pragma strict_gs_check(on)

// FUNCTION: 0x0061FBA0
bool __cdecl DateTimeLocalization::ReadColumnForTag(void* tag, unsigned int columnHash, void* outString)
{
    bool found = false;
    GdaStore* store = 0;
    if (g_rules != 0) {
        store = g_rules->gdaStore;
    }
    if (store != 0) {
        C2DASource* table = reinterpret_cast<C2DASource*>(store->FindTable(0xa2));
        if (table != 0) {
            // Slot 0x14 returns the row count; the shared header leaves its return untyped.
            typedef unsigned int (__thiscall *RowCountMethod)(C2DASource*);
            int count = (int)((RowCountMethod)(*(void***)table)[5])(table);
            int row = 0;
            if (count > 0) {
                do {
                    {
                        std::wstring s;
                        table->GetStringByRowIndex(row, 0x2496775e, &s);
                        if (((ECBase::ECString*)&s)->operator==(*(const ECBase::ECString*)tag)) {
                            table->GetStringByRowIndex(row, columnHash, outString);
                            found = true;
                            break;
                        }
                    }
                    ++row;
                } while (row < count);
            }
        }
    }
    return found;
}
