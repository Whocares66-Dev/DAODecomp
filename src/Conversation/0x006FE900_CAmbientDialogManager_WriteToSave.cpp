#include "CAmbientDialogManager.h"
#include "AmbientDialogEntry.h"
#include "Conversation.h"
#include "Gff4/BlockRef.h"

static __forceinline void SetUInt32Const(Gff4::BlockRef& ref, unsigned int fieldId, const unsigned int& value)
{
    ref.SetUInt32(fieldId, (void*)&value);
}

// FUNCTION: 0x006FE900
void CAmbientDialogManager::WriteToSave(Gff4::BlockRef* saveStruct)
{
    if (!saveStruct->block)
        return;

    Gff4::BlockRef list;
    saveStruct->GetStructListField(&list, 0x4092);
    if (!list.block)
        return;

    list.ResizeList(entries.size());
    unsigned int index = 0;
    ECBase::ECHashMap<unsigned int, AmbientDialogEntry*>::Cursor it = entries.First();
    while (it.second) {
        AmbientDialogEntry* entry = entries.GetValue(it);
        if (entry) {
            Gff4::BlockRef elem;
            list.GetStructListElement(&elem, index++);
            elem.SetUInt32(0x4093, &entry->owner);
            elem.SetUInt32(0x4094, &entry->speaker);
            elem.SetStringById(0x4095, &entry->conversation->GetResRef());
            Conversation* conv = entry->conversation;
            unsigned int line = (unsigned int)conv->currentLine;
            SetUInt32Const(elem, 0x4096, conv->GetLineLocString(line).stringId + 0u);
        }
        entries.Next(it);
    }
}
