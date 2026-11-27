extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
#include "PlotManager.h"
#include "Gff4/BlockRef.h"
#include "CClientExoApp.h"
#include "Journal.h"

template<> std::vector<ECBase::ECString>::~vector();
template<> __forceinline ECBase::ECDynArray<ECBase::ECString>::~ECDynArray() {}

static __forceinline void CopyBlockRef(Gff4::BlockRef& dest, const Gff4::BlockRef& src)
{
    Gff4::Block* block = src.block;
    unsigned int offset = src.unk4;
    unsigned int type = src.offset;
    dest.block = block;
    dest.unk4 = offset;
    dest.offset = type;
}

// FUNCTION: 0x0075CE00
void PlotManager::WriteToSave(Gff4::BlockRef* plmr)
{
    unsigned int index = 0;
    if (!plmr->block)
        return;
    Gff4::BlockRef list;
    plmr->GetStructListField(&list, 0x4011);
    if (list.block) {
        list.ResizeList(plots.size());
        typedef ECBase::ECHashMap<ECBase::ECString, PlotEntry>::Cursor Cursor;
        Cursor cursor;
        if (plots.empty()) {
            cursor.second = false;
        } else {
            cursor.first = plots.begin();
            cursor.second = true;
        }
        _ReadWriteBarrier();
        while (cursor.second) {
            PlotEntry& entry = plots.GetValue(cursor);
            ECBase::ECString name(plots.GetKey(cursor));
            Gff4::BlockRef element;
            CopyBlockRef(element, *static_cast<Gff4::BlockRef*>(list.GetStructListElement(&Gff4::BlockRef(), index)));
            element.SetStringById(0x4012, &name);
            element.SetUInt32(0x4013, &entry.a2);
            element.SetUInt32(0x4014, &entry.a3);
            element.SetUInt32(0x4015, &entry.a4);
            element.SetUInt32(0x4016, &entry.a5);
            ++index;
            plots.Next(cursor);
        }
    }
    if (plmr->HasField(0x4089)) {
        ECBase::ECDynArray<ECBase::ECString> names(0);
        g_clientExoApp->GetJournal()->GetUnreadCodexEntryNames(names);
        Gff4::BlockRef field;
        plmr->GetStructFieldRef(&field, 0x4089);
        unsigned int count = names.size();
        field.ResizeList(count);
        for (unsigned int i = 0; i < count; ++i)
            field.SetListElementString(i, &names[i]);
    }
}
