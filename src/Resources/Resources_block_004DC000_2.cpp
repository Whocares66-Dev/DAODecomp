#include "Gff4/Block.h"
#include "Map.h"
#include <string.h>
#include "Gff4/TemplateView.h"
#include "Gff4/TypeWord.h"
#include "Gff4/Template.h"  // verified class header (tools/adopt.py)
#include "Gff4/Field.h"  // verified class header (tools/adopt.py)

extern const unsigned int DAT_00AF0F9C;

void __cdecl _invalid_parameter_noinfo();


namespace Gff4 {
// BuildTemplate operates on the aligned definition used by ExpandStructTemplates.

class File {
public:
    struct FieldLess {
        File* file;
        FieldLess(File* f) : file(f) {}
        bool operator()(const Field& a, const Field& b);
    };
    unsigned GetTypeAlignment(TypeWord);
    unsigned GetTypeSize(TypeWord);
    Template BuildTemplate(Template value);
};
}

__forceinline void InitializeField(Gff4::Field& field, unsigned id, unsigned type, unsigned offset) {
    memset(&field, 0, sizeof(field));
    field.unk0 = id;
    field.typeWord = type;
    field.unk08 = offset;
}

class GdaBackend {
public:
    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual void* vfn6(unsigned int id);
    virtual void vfn7();
    virtual void vfn8();
    virtual void vfn9();
    virtual void vfn10();
    virtual void vfn11();
    virtual bool vfn12(int row, void* worksheet, void* text);
};

class GdaStore {
public:
    int pad0[12];
    GdaBackend* backend;   // +0x30

    bool GetRowWorksheet(int row, void* text);
};

// From src/Resources/0x004DC680_Gff4_Block_RemoveChild.cpp
// FUNCTION: 0x004DC680
bool Gff4::Block::RemoveChild(unsigned int offset)
{
    typedef Map<unsigned int, Block*> ChildMap;
    if (this->children != 0) {
        ChildMap::Tree::iterator it;
        bool found = false;
        {
            ChildMap::Iterator result = static_cast<ChildMap*>(this->children)->TryFind(offset);
            if (result.valid) {
                it = result.it;
                found = true;
            }
        }
        if (found) {
            Block* child = it->second;
            if (child != 0) {
                child->Clear();
                delete child;
            }
            static_cast<ChildMap*>(this->children)->entries.erase(it);
        }
        if (static_cast<ChildMap*>(this->children)->entries.size() == 0) {
            delete static_cast<ChildMap*>(this->children);
            this->children = 0;
        }
    }
    WriteUint32(offset, &DAT_00AF0F9C);
    return true;
}

// From src/Resources/0x004DDE40_Gff4_File_BuildTemplate.cpp
// FUNCTION: 0x004DDE40
Gff4::Template Gff4::File::BuildTemplate(Template value)
{
    Field* last = value.fields.end()._Myptr;
    Field* first = value.fields.begin()._Myptr;
    std::_Sort(first, last, last - first, FieldLess(this));

    unsigned total = 0;
    unsigned i = 0;
    if (value.fieldCount > 0) {
        do {
            Field& field = value.fields[i];
            unsigned alignment = GetTypeAlignment(*(TypeWord*)&field.typeWord);
            total += (alignment - total % alignment) % alignment;
            field.unk08 = total;
            total += GetTypeSize(*(TypeWord*)&field.typeWord);
            ++i;
        } while (i < value.fieldCount);
    }

    if (value.fieldCount) {
        Field& firstField = value.fields[0];
        unsigned alignment = GetTypeAlignment(*(TypeWord*)&firstField.typeWord);
        total += (alignment - total % alignment) % alignment;
    }

    Field* data = const_cast<Field*>(value.fields.GetData());
    TemplateView view;
    view.unk0 = 0;
    view.unk4 = 0;
    view.record = (TemplateRecord*)&value;
    view.fields = data;

    Template result;
    ECBase::ECDynArray<Field>& fields = result.fields;
    result.templateId = view.GetLabel();
    result.unkC = total;
    for (unsigned i = 0; i < (unsigned)view.GetFieldCount(); ++i) {
        Field* source = (Field*)view.GetFieldByIndex(i);
        Field field;
        InitializeField(field, source->unk0, source->typeWord, source->unk08);
        fields.push_back(field);
        result.fieldCount = result.fields.size();
    }
    return result;
}

// From src/Resources/0x004DF530_GdaStore_GetRowWorksheet.cpp
// FUNCTION: 0x004DF530
bool GdaStore::GetRowWorksheet(int row, void* text)
{
    if (backend == 0)
        return false;
    void* ws = backend->vfn6(0xabd5a48d);
    return backend->vfn12(row, ws, text);
}
