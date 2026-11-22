#include <string.h>
#include "Gff4/TemplateView.h"
#include "Gff4/TypeWord.h"

void __cdecl _invalid_parameter_noinfo();

namespace Gff4 {
struct Field {
    unsigned id;
    TypeWord typeWord;
    unsigned offset;

    Field(unsigned fieldId, unsigned type, unsigned fieldOffset) : typeWord(0) {
        memset(this, 0, sizeof(*this));
        id = fieldId;
        typeWord.value = type;
        offset = fieldOffset;
    }
};
}

namespace std {
template<class T> class vector {
public:
    vector(unsigned int n);
    void push_back(const T& value);
    void _Tidy() throw();
    ~vector() { _Tidy(); }

    unsigned int proxy;
    T* first;
    T* last;
    T* end;
    static T s_default;

    __forceinline unsigned size() const {
        return first == 0 ? 0 : (unsigned)(last - first);
    }
    __forceinline T* begin() {
        T* p = first;
        if (p > last)
            _invalid_parameter_noinfo();
        return p;
    }
    __forceinline T* finish() {
        T* p = last;
        if (first > p)
            _invalid_parameter_noinfo();
        return p;
    }
    __forceinline T& operator[](unsigned i) {
        return i < size() ? first[i] : s_default;
    }
    __forceinline T* data() {
        if (size()) {
            T* p = first;
            if (p > last)
                _invalid_parameter_noinfo();
            if (p >= last)
                _invalid_parameter_noinfo();
            return p;
        }
        return 0;
    }
    __forceinline T& front() {
        if (size() <= 0)
            _invalid_parameter_noinfo();
        return *first;
    }
};

template<class Iterator, class Distance, class Compare>
void _Sort(Iterator, Iterator, Distance, Compare);
}

namespace Gff4 {
struct Template {
    unsigned label, fieldCount, unk8, structSize;
    std::vector<Field> items;

    Template() : items((memset(&label, 0, sizeof(TemplateRecord)), 0)) {}
};

class File {
public:
    struct FieldAlignmentGreater {
        File* file;
        FieldAlignmentGreater(File* f) : file(f) {}
    };
    unsigned GetTypeAlignment(TypeWord);
    unsigned GetTypeSize(TypeWord);
    Template MakeAlignedStruct(Template value);
};
}

// FUNCTION: 0x00A2BB00
Gff4::Template Gff4::File::MakeAlignedStruct(Template value)
{
    Field* last = value.items.finish();
    Field* first = value.items.begin();
    std::_Sort<Field*, int, FieldAlignmentGreater>(first, last, last - first, FieldAlignmentGreater(this));

    unsigned total = 0;
    unsigned i = 0;
    if (value.fieldCount > 0) {
        do {
            Field& field = value.items[i];
            unsigned alignment = GetTypeAlignment(field.typeWord);
            total += (alignment - total % alignment) % alignment;
            field.offset = total;
            total += GetTypeSize(field.typeWord);
            ++i;
        } while (i < value.fieldCount);
    }

    if (value.fieldCount) {
        Field& firstField = value.items.size() ? value.items.front() : std::vector<Field>::s_default;
        unsigned alignment = GetTypeAlignment(firstField.typeWord);
        total += (alignment - total % alignment) % alignment;
    }

    Field* data = value.items.data();
    TemplateView view;
    view.unk0 = 0;
    view.unk4 = 0;
    view.record = (TemplateRecord*)&value;
    view.fields = data;

    Template result;
    std::vector<Field>& fields = result.items;
    result.label = view.GetLabel();
    result.structSize = total;
    for (unsigned i = 0; i < (unsigned)view.GetFieldCount(); ++i) {
        Field* source = (Field*)view.GetFieldByIndex(i);
        Field field(source->id, source->typeWord.value, source->offset);
        fields.push_back(field);
        result.fieldCount = fields.size();
    }
    return result;
}

