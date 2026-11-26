#include "Gff4/Field.h"
#include "Gff4/TemplateView.h"
#include "Gff4/TypeWord.h"
#include "Gff4/BlockRef.h"
#include "Gff4/Block.h"
#include "Gff4/File.h"
#include "AddInRecord.h"

class SaveGame {
public:
    Gff4::BlockRef* GetRootStruct(Gff4::BlockRef* result);
};

class CClientExoApp {
public:
    char pad0[0x14c];
    SaveGame* saveGame;
};

extern CClientExoApp* g_clientExoApp;

class AddInList : public ECBase::ECDynArray<AddInRecord> {
public:
    int WriteToSave();
    __forceinline AddInRecord& Pick(unsigned index) {
        if (RawFirst() != 0) {
            if (index < InlineSize()) {
                return CheckedAt(index);
            }
        }
        return s_default;
    }
};

__declspec(noinline) inline void Gff4::BlockRef::SetStringById(unsigned int id, void* value)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field* field = static_cast<Gff4::Field*>(view.FindFieldById(id));
    if (field != 0) {
        unsigned int tw = field->typeWord;
        if (!((tw >> 31) & 1) && !((tw >> 29) & 1) && !((tw >> 30) & 1) && (tw & 0xffff) == 0xe) {
            block->SetStringPtr(field->unk08 + unk4, reinterpret_cast<wchar_t**>(value));
        }
    }
}

// FUNCTION: 0x005F03D0
int AddInList::WriteToSave() {
    Gff4::BlockRef root, list, element, temp;
    g_clientExoApp->saveGame->GetRootStruct(&root);
    if (root.block) {
        root.GetStructListField(&list, 0x3e86);
        if (list.block) {
            unsigned count = 0;
            for (unsigned i = 0; i < GetCount(); ++i) {
                if (Pick(i).field15d && (!Pick(i).b15e ||
                    (static_cast<AddInRecord*>(At(i))->b15e && static_cast<AddInRecord*>(At(i))->b15f))) {
                    ++count;
                }
            }
            list.ResizeList(count);

            unsigned out = 0;
            for (unsigned i = 0; i < GetCount(); ++i) {
                if (Pick(i).field15d && (!Pick(i).b15e ||
                    (Pick(i).b15e && Pick(i).b15f))) {
                    const Gff4::BlockRef& src = *static_cast<Gff4::BlockRef*>(list.GetStructListElement(&temp, out++));
                    Gff4::Block* b = src.block;
                    unsigned o = src.unk4;
                    unsigned t = src.offset;
                    element.block = b;
                    element.unk4 = o;
                    element.offset = t;
                    element.SetStringById(0x4024, &Pick(i).w1c);
                    element.SetStringById(0x4025, &Pick(i).w17c);
                    element.SetStringById(0x4026, &Pick(i).w198);
                    element.SetStringById(0x4027, &Pick(i).w1b4);
                    element.SetStringById(0x4028, &Pick(i).w1d0);
                    element.SetStringById(0x4029, &Pick(i).w1ec);
                    element.SetStringById(0x402a, &Pick(i).w208);
                    element.SetStringById(0x402b, &Pick(i).w224);
                    element.SetStringById(0x402c, &Pick(i).w240);
                    element.SetStringById(0x402d, &Pick(i).w25c);
                    element.SetStringById(0x402e, &Pick(i).w278);
                }
            }
        }
    }
    return 1;
}
