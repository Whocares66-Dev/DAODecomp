#include "Gff4/Field.h"
#include "Gff4/TemplateView.h"
#include "Gff4/TypeWord.h"
#include "Legacy/AddInRecordStandIns.h"

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace Gff4 {
class File {
public:
    void* GetTemplateViewRef(TemplateView* out, unsigned int index);
};

class Block {
public:
    File* file;
    void SetString(unsigned int field, void* text);
};

class BlockRef {
public:
    Block* block;
    unsigned offset;
    unsigned typeWord;

    __forceinline BlockRef& operator=(const BlockRef& other) {
        Block* newBlock = other.block;
        unsigned newOffset = other.offset;
        unsigned newType = other.typeWord;
        block = newBlock;
        offset = newOffset;
        typeWord = newType;
        return *this;
    }

    BlockRef* GetStructListField(BlockRef* result, unsigned id);
    BlockRef* GetStructListElement(BlockRef* result, unsigned index);
    void ResizeList(unsigned count);
    void SetStringById(unsigned id, const std::wstring& value);
};
}

void Gff4::BlockRef::SetStringById(unsigned int id, const std::wstring& value)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, typeWord);
    Gff4::Field* field = static_cast<Gff4::Field*>(view.FindFieldById(id));
    if (field != 0) {
        unsigned int tw = field->typeWord;
        bool neg = ((tw >> 31) & 1) != 0;
        if (!neg) {
            bool f29 = ((tw >> 29) & 1) != 0;
            if (!f29) {
                bool f30 = ((tw >> 30) & 1) != 0;
                if (!f30) {
                    if ((tw & 0xffff) == 0xe) {
                        block->SetString(field->unk08 + offset, const_cast<std::wstring*>(&value));
                    }
                }
            }
        }
    }
}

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

// The record-array specialization supplies the layout and operations used here;
// the verified header declares only the primary template's assignment interface.
namespace ECBase {
template<> class ECDynArray<AddInRecord> {
public:
    int unk0;
    AddInRecord* begin;
    AddInRecord* end;
    static AddInRecord s_default;

    unsigned GetCount();
    AddInRecord* At(unsigned index);

    __forceinline unsigned size() const {
        return begin == 0 ? 0 : static_cast<unsigned>(end - begin);
    }
    __forceinline AddInRecord& checked(unsigned index) {
        if (!(index < size())) {
            _invalid_parameter_noinfo();
        }
        return begin[index];
    }
    __forceinline AddInRecord& operator[](unsigned index) {
        if (begin != 0) {
            if (index < size()) {
                return checked(index);
            }
        }
        return s_default;
    }
};
}

class AddInList : public ECBase::ECDynArray<AddInRecord> {
public:
    int WriteToSave();
};

// FUNCTION: 0x005F03D0
int AddInList::WriteToSave() {
    Gff4::BlockRef root, list, element, temp;
    g_clientExoApp->saveGame->GetRootStruct(&root);
    if (root.block) {
        root.GetStructListField(&list, 0x3e86);
        if (list.block) {
            unsigned count = 0;
            for (unsigned i = 0; i < GetCount(); ++i) {
                if ((*this)[i].field15d && (!(*this)[i].b15e ||
                    (At(i)->b15e && At(i)->b15f))) {
                    ++count;
                }
            }
            list.ResizeList(count);

            unsigned out = 0;
            for (unsigned i = 0; i < GetCount(); ++i) {
                if ((*this)[i].field15d && (!(*this)[i].b15e ||
                    ((*this)[i].b15e && (*this)[i].b15f))) {
                    element = *list.GetStructListElement(&temp, out++);
                    element.SetStringById(0x4024, (*this)[i].w1c);
                    element.SetStringById(0x4025, (*this)[i].w17c);
                    element.SetStringById(0x4026, (*this)[i].w198);
                    element.SetStringById(0x4027, (*this)[i].w1b4);
                    element.SetStringById(0x4028, (*this)[i].w1d0);
                    element.SetStringById(0x4029, (*this)[i].w1ec);
                    element.SetStringById(0x402a, (*this)[i].w208);
                    element.SetStringById(0x402b, (*this)[i].w224);
                    element.SetStringById(0x402c, (*this)[i].w240);
                    element.SetStringById(0x402d, (*this)[i].w25c);
                    element.SetStringById(0x402e, (*this)[i].w278);
                }
            }
        }
    }
    return 1;
}
