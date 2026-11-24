#include <string.h>
#include "Gff4/TemplateView.h"
#include "Gff4/TypeWord.h"
#include "Gff4/Template.h"  // verified class header (tools/adopt.py)
#include "Gff4/Field.h"  // verified class header (tools/adopt.py)

void __cdecl _invalid_parameter_noinfo();


namespace Gff4 {
// MakeAlignedStruct uses the aligned definition passed by FlatFile::AddAlignedTemplate.

class File {
public:
    struct FieldAlignmentGreater {
        File* file;
        FieldAlignmentGreater(File* f) : file(f) {}
        bool operator()(const Field& a, const Field& b);
    };
    unsigned GetTypeAlignment(TypeWord);
    unsigned GetTypeSize(TypeWord);
    Template MakeAlignedStruct(Template value);
};
}

__forceinline void InitializeField(Gff4::Field& field, unsigned id, unsigned type, unsigned offset) {
    memset(&field, 0, sizeof(field));
    field.unk0 = id;
    field.typeWord = type;
    field.unk08 = offset;
}

// FUNCTION: 0x00A2BB00
Gff4::Template Gff4::File::MakeAlignedStruct(Template value)
{
    Field* last = value.fields.end()._Myptr;
    Field* first = value.fields.begin()._Myptr;
    std::_Sort(first, last, last - first, FieldAlignmentGreater(this));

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

