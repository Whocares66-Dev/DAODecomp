#include "ECBase/ECString.h"
#include "Math/VectorUA4f.h"

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// The recovered headers describe different portions of the same table.
#define std key_std
#define ECBase key_strings
// These two static functions are also referenced by the original implementation.
#define s_instance s_instance; static void RegisterWellKnown(); \
    static Entry* CreateEntry(ScriptVariableNames*, wchar_t*, unsigned, Entry*)
#include "ScriptVariableKey.h"
#undef s_instance
#undef std
#undef ECBase

namespace entry_types {
#include "ScriptVariableNames/Entry.h"
}

namespace table_types {
namespace std { using ::std::allocator; }
#include "ScriptVariableNames.h"
}
typedef table_types::ScriptVariableNames NameTable;
typedef NameTable::Entry NameEntry;

template<> void std::vector<NameEntry*>::push_back(NameEntry* const&);

extern unsigned char DAT_00C2C108;

__forceinline unsigned StringCRC(ECBase::ECString* str, int n) {
    if (str->layout().capacity18 >= 8) {
        // Keep the CRC argument setup within the selected storage branch.
        _ReadWriteBarrier();
        str = (ECBase::ECString*)str->layout().data4;
        return Crc32Wide(str, n);
    }
    return Crc32Wide(&str->layout().data4, n);
}

// The executable uses a void initializer with the key in ECX.
// FUNCTION: 0x004E8750
__declspec(noinline) void __fastcall Init(ScriptVariableKey* key, void*, void* table, wchar_t* name, int mode) {
    int length = wcslen(name);
    if (!DAT_00C2C108)
        ScriptVariableNames::RegisterWellKnown();

    if (!*name) {
        key->mode = 0;
        key->table = 0;
        return;
    }

    key->table = (ScriptVariableNames*)table;
    unsigned bucket = Crc32Wide(name, length);
    NameTable* inst = reinterpret_cast<NameTable*>(key->table);
    if (!inst)
        inst = reinterpret_cast<NameTable*>(&ScriptVariableNames::s_instance);
    bucket &= 0xfff;

    NameEntry* e = inst->buckets[bucket];
    while (e) {
        if (reinterpret_cast<entry_types::ScriptVariableNames::Entry*>(e)->NameEquals_wcharptr((unsigned short*)name) != false) {
            key->mode = e->id;
            if (mode == 2) {
                ::ECBase::ECString* str = reinterpret_cast<::ECBase::ECString*>(e->padC);
                str->Assign(name);
                e->nameCRC = StringCRC(str, str->size());
            }
            return;
        }
        e = e->next;
    }

    if (!mode) {
        key->mode = 0;
        return;
    }

    mode = 0;
    reinterpret_cast<::std::vector<NameEntry*>&>(inst->entries).push_back(*(NameEntry**)&mode);
    key->mode = inst->entries.size() - 1;
    e = reinterpret_cast<NameEntry*>(ScriptVariableNames::CreateEntry(key->table, name, key->mode,
                reinterpret_cast<ScriptVariableNames::Entry*>(inst->buckets[bucket])));
    inst->buckets[bucket] = e;
    reinterpret_cast<ScriptVariableNames*>(inst)->entries.Get(key->mode) = reinterpret_cast<ScriptVariableNames::Entry*>(e);
}

ScriptVariableKey::ScriptVariableKey(void* table, wchar_t* name, int mode) {
    Init(this, 0, table, name, mode);
}