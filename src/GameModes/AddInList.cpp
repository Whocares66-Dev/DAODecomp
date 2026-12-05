#include "PCH/GamePCH.h"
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
                        block->SetString(field->offset + blockOffset, static_cast<std::wstring *>(value));
                    }
                }
            }
        }
    }
}

// FUNCTION: 0x005EDB60 std::vector<AddInXmlEntry>::size
template std::vector<AddInXmlEntry>::size_type std::vector<AddInXmlEntry>::size() const;
