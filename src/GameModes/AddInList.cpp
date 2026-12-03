#include "AddInXmlEntry.h"
#include "Gff4/Field.h"
#include "Gff4/TemplateView.h"
#include "Gff4/TypeWord.h"
#include "Gff4/BlockRef.h"
#include "Gff4/Block.h"
#include "Gff4/File.h"
#include "AddInRecord.h"
#include "AddInList.h"
#include "CClientExoApp.h"
#include "SaveGame.h"

static __forceinline AddInRecord &PickAddIn(AddInList &list, unsigned index)
{
    if (list.RawFirst() != 0 && index < list.InlineSize())
    {
        return list.CheckedAt(index);
    }
    return ECBase::ECDynArray<AddInRecord>::s_default;
}

inline __declspec(noinline) void Gff4::BlockRef::SetStringById(unsigned int id, void *value)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field *field = static_cast<Gff4::Field *>(view.FindFieldById(id));
    if (field != 0)
    {
        unsigned int tw = field->typeWord;
        bool neg = ((tw >> 31) & 1) != 0;
        if (!neg)
        {
            bool f29 = ((tw >> 29) & 1) != 0;
            if (!f29)
            {
                bool f30 = ((tw >> 30) & 1) != 0;
                if (!f30)
                {
                    if ((tw & 0xffff) == 0xe)
                    {
                        block->SetString(field->unk08 + blockOffset, static_cast<std::wstring *>(value));
                    }
                }
            }
        }
    }
}

// FUNCTION: 0x005F03D0
int AddInList::WriteToSave()
{
    Gff4::BlockRef root = g_clientExoApp->saveGame->GetRootStruct();
    Gff4::BlockRef list, element, temp;
    if (root.block)
    {
        root.GetStructListField(&list, 0x3e86);
        if (list.block)
        {
            unsigned count = 0;
            for (unsigned i = 0; i < GetCount(); ++i)
            {
                if (PickAddIn(*this, i).field15d &&
                    (!PickAddIn(*this, i).b15e ||
                     (static_cast<AddInRecord *>(At(i))->b15e && static_cast<AddInRecord *>(At(i))->b15f)))
                {
                    ++count;
                }
            }
            list.ResizeList(count);

            unsigned out = 0;
            for (unsigned i = 0; i < GetCount(); ++i)
            {
                if (PickAddIn(*this, i).field15d &&
                    (!PickAddIn(*this, i).b15e || (PickAddIn(*this, i).b15e && PickAddIn(*this, i).b15f)))
                {
                    const Gff4::BlockRef &src = *static_cast<Gff4::BlockRef *>(list.GetStructListElement(&temp, out++));
                    Gff4::Block *b = src.block;
                    unsigned o = src.blockOffset;
                    unsigned t = src.offset;
                    element.block = b;
                    element.blockOffset = o;
                    element.offset = t;
                    element.SetStringById(0x4024, &PickAddIn(*this, i).w1c);
                    element.SetStringById(0x4025, &PickAddIn(*this, i).w17c);
                    element.SetStringById(0x4026, &PickAddIn(*this, i).w198);
                    element.SetStringById(0x4027, &PickAddIn(*this, i).w1b4);
                    element.SetStringById(0x4028, &PickAddIn(*this, i).w1d0);
                    element.SetStringById(0x4029, &PickAddIn(*this, i).w1ec);
                    element.SetStringById(0x402a, &PickAddIn(*this, i).w208);
                    element.SetStringById(0x402b, &PickAddIn(*this, i).w224);
                    element.SetStringById(0x402c, &PickAddIn(*this, i).w240);
                    element.SetStringById(0x402d, &PickAddIn(*this, i).w25c);
                    element.SetStringById(0x402e, &PickAddIn(*this, i).w278);
                }
            }
        }
    }
    return 1;
}

// FUNCTION: 0x005EDB60 std::vector<AddInXmlEntry>::size
template std::vector<AddInXmlEntry>::size_type std::vector<AddInXmlEntry>::size() const;
