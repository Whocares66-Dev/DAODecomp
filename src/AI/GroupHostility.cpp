#include "GroupHostility.h"
#include "HostilityRow.h"  // verified class header (tools/adopt.py)
#include "Gff4/BlockRef.h"
#include "HostilityRow.h"
#include "ECBase/ECDynArray.h"
#include <string.h>
#include <vector>
#include "Gff4/Template.h"
#include "Gff4/RootedFile.h"
#include "AIMaster.h"

struct AICreature { char pad0[0x3b8]; int unk3B8; int unk3BC; unsigned int group3C0; };

template<> void std::vector<HostilityRow*>::resize(size_type count);

extern "C" void __cdecl _invalid_parameter_noinfo();

__forceinline void AddFieldInline(Gff4::Template* parent, unsigned int id, unsigned int v) { parent->AddField(id, Gff4::FieldType(v)); }


// From src/AI/0x0064B900_GroupHostility_IsCreatureHostile.cpp
// FUNCTION: 0x0064B900
int GroupHostility::IsCreatureHostile(void* first, void* second)
{
    if (!first || !second) return 0;
    AICreature* a = (AICreature*)first;
    AICreature* b = (AICreature*)second;
    unsigned int x = a->group3C0, y = b->group3C0;
    unsigned int hi, lo;
    if (x > y) { hi = x; lo = y; } else { hi = y; lo = x; }
    if ((a->unk3B8 == 1 || b->unk3B8 == 1) && hi != lo) {
        if (!(a->unk3BC == 1 || b->unk3BC == 1)) return 0;
    } else {
        HostilityRow* row = FindHostilityRow(hi);
        if (!(row && row->IsHostileTo(lo))) return 0;
    }
    return 1;
}

// From src/Scripting/0x0064B9A0_GroupHostility_ForScript_GetGroupHostility.cpp
// FUNCTION: 0x0064B9A0
int GroupHostility::ForScript_GetGroupHostility(unsigned int a, unsigned int b)
{
    if (a != b) {
        unsigned int group = a;
        if (a <= b)
            group = b;
        HostilityRow* row = FindHostilityRow(group);
        if (row != 0) {
            if (!(a < b))
                a = b;
            return row->IsHostileTo(a);
        }
    }
    return 0;
}

// From src/AI/0x0064B9E0_GroupHostility_IsCreatureHostileToGroup.cpp
// FUNCTION: 0x0064B9E0
int GroupHostility::IsCreatureHostileToGroup(unsigned int group, void* creature)
{
    if (creature == 0) {
        return 0;
    }
    AICreature* c = (AICreature*)creature;
    unsigned int groupId = c->group3C0;
    int result = 0;
    if (group == groupId) {
        return 0;
    }
    unsigned int hi = group;
    if (group > groupId) {
        hi = group;
    } else {
        hi = groupId;
    }
    HostilityRow* row = FindHostilityRow(hi);
    if (row != 0) {
        if (group < groupId) {
            groupId = group;
        }
        result = row->IsHostileTo(groupId);
    }
    if (c->unk3B8 != 0) {
        result = c->unk3BC;
    }
    return result;
}

// From src/AI/0x0064BA50_GroupHostility_SaveHostility.cpp
// FUNCTION: 0x0064BA50
void GroupHostility::SaveHostility(void* saveStruct)
{
    ECBase::ECDynArray<HostilityRow*>* v;
    Gff4::BlockRef local;
    int elem[3];
    if (*(int*)saveStruct != 0) {
        ((Gff4::BlockRef*)saveStruct)->GetStructListField(&local, 0x4042);
        if (local.block != 0) {
            v = hostility;
            if (v == 0) {
                local.ResizeList(0);
                return;
            }
            unsigned int n = v->size();
            local.ResizeList(n);
            for (unsigned int index = 0; index < n; ++index) {
                HostilityRow* row = (*v)[index];
                local.GetStructListElement(elem, index);
                row->Save(elem);
            }
        }
    }
}

// From src/AI/0x0064BE80_GroupHostility_ClearHostility.cpp
// FUNCTION: 0x0064BE80
void GroupHostility::ClearHostility() {
 if (hostility) {
  int count = hostility->size();
  for (int i = count - 1; i >= 0; --i) {
   HostilityRow* row = (*hostility)[i];
   if (row) { row->Clear(); delete row; }
   hostility->RemoveAt(i);
  }
  hostility->resize(0);
 }
}

// From src/Scripting/0x0064C060_GroupHostility_ForScript_SetGroupHostility.cpp
// FUNCTION: 0x0064C060
int GroupHostility::ForScript_SetGroupHostility(unsigned int a, unsigned int b, int c)
{
    AIMaster* master = reinterpret_cast<AIMaster*>(this);
    if (a == b) {
        return 0;
    }
    if (ForScript_GetGroupHostility(a, b) == c) {
        return 0;
    }
    HostilityRow* row;
    if (a > b) {
        row = FindHostilityRow(a);
        if (row == 0) {
            row = FindOrCreateHostilityRow(a);
            if (row == 0) {
                goto done;
            }
        }
        if (c == 1) {
            row->AddHostileGroup(b);
        } else {
            row->RemoveHostileGroup(b);
        }
    } else {
        if (b <= a) {
            goto done;
        }
        row = FindHostilityRow(b);
        if (row == 0) {
            row = FindOrCreateHostilityRow(b);
            if (row == 0) {
                goto done;
            }
        }
        if (c == 1) {
            row->AddHostileGroup(a);
        } else {
            row->RemoveHostileGroup(a);
        }
    }
done:
    master->RefreshPerceptionForGroupChange(a, b);
    return 1;
}

// From src/AI/0x0064C260_GroupHostility_Save.cpp
// FUNCTION: 0x0064C260
void GroupHostility::Save(Gff4::Template* parent, Gff4::RootedFile* file)
{
    Gff4::Template local(0x31474d47);
    reinterpret_cast<void (__cdecl *)(void*, Gff4::RootedFile*)>(&HostilityRow::DefineSaveStruct)(&local, file);
    AddFieldInline(parent, 0x4042, file->AddTemplate(&local) | 0xc0000000);
}
