#include "CreatureAbilities.h"
#include "QuickslotEntry.h"
#include "Gff4/BlockRef.h"

extern unsigned int g_quickbarFieldIds[5];

// Explicit out-of-line specialization: std::map<int, QuickslotEntry*>::insert (0x00A5F4B0)
template<> std::pair<std::map<int, QuickslotEntry*>::iterator, bool>
std::map<int, QuickslotEntry*>::insert(const std::map<int, QuickslotEntry*>::value_type& val);

// FUNCTION: 0x0062C3D0
void CreatureAbilities::LoadQuickbars(Gff4::BlockRef* saveStruct)
{
    struct BarIter {
        unsigned int defaultDword;
        unsigned int fieldByteOffset;
    } state;
    unsigned char defaultByte;
    Map<int, QuickslotEntry*>* bar = quickbars;
    state.fieldByteOffset = 0;
    do {
        Gff4::BlockRef list;
        saveStruct->GetStructListField(&list, *(unsigned int*)((char*)g_quickbarFieldIds + state.fieldByteOffset));
        if (list.block != 0) {
            unsigned int index = 0;
            if (index < list.GetListCount()) {
                state.defaultDword = 0;
                do {
                    Gff4::BlockRef elem;
                    list.GetStructListElement(&elem, index);
                    int entryId = (int)elem.GetRawDword(0x3fb7, &state.defaultDword);
                    if (entryId != 0) {
                        QuickslotEntry* entry = new QuickslotEntry;
                        entry->unk0 = entryId;
                        entry->name.Assign(elem.GetWideStringPointer(0x3fb8, (const wchar_t*)0));
                        entry->resRef.SetFromWideCString(elem.GetWideStringPointer(0x3fbf, (const wchar_t*)0));
                        int slot = (int)index;
                        if (elem.HasField(0x3fcb)) {
                            unsigned int fallback = 0;
                            unsigned char savedSlot = elem.GetUInt8(0x3fcb, (unsigned char*)&fallback);
                            slot = (int)(char)savedSlot;
                        }
                        bar->entries.insert(std::pair<const int, QuickslotEntry*>(slot, entry));
                        quickslotsDirty = true;
                    }
                    ++index;
                } while (index < list.GetListCount());
            }
        }
        ++bar;
        state.fieldByteOffset += 4;
    } while (state.fieldByteOffset < 0x14);

    if (saveStruct->HasField(0x3fbd)) {
        unsigned int fallback = (unsigned int)activeQuickbar;
        int v = (int)saveStruct->GetRawDword(0x3fbd, &fallback);
        if (v < 5) {
            activeQuickbar = v;
        }
    }

    if (saveStruct->HasField(0x3fbe)) {
        defaultByte = quickbarLocked.Get();
        quickbarLocked.Set(saveStruct->GetUInt8(0x3fbe, &defaultByte) != 0);
    }

    if (saveStruct->HasField(0x3fc9)) {
        defaultByte = (unsigned char)autoLevelUp.Get();
        autoLevelUp.Set((int)(char)saveStruct->GetUInt8(0x3fc9, &defaultByte));
    }

    if (saveStruct->HasField(0x3fd3)) {
        unsigned int fallback = 0;
        moduleList = saveStruct->GetStringById(0x3fd3, *(const ECBase::ECString*)&fallback);
    }

    if (saveStruct->HasField(0x3fd4)) {
        state.defaultDword = 0;
        moduleOverrideList = saveStruct->GetStringById(0x3fd4, *(const ECBase::ECString*)&state.defaultDword);
    }
}
