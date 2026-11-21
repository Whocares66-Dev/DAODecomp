#include <intrin.h>
#pragma intrinsic(_ReadBarrier)

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* end;

    void push_back(const T& value);
    void resize(unsigned int count);

    __forceinline unsigned int size() const {
        return first ? last - first : 0;
    }

    __forceinline T& operator[](unsigned int i) {
        if (i >= size())
            _invalid_parameter_noinfo();
        return first[i];
    }
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
};
}

namespace Gff4 {
class Block;
struct Field;

struct ListResult {
    const unsigned int* header;
    Block* block;
    unsigned int imageSize;
};

class TemplateView {
public:
    int pad[4];
    int GetLabel();
    Field* FindFieldById(unsigned int fieldId);
};

class StructReader {
public:
    Block* block;
    unsigned int imageSize;
    unsigned int typeIndex;
    void* dataPtr;

    TemplateView* GetTemplateView(TemplateView* out);
    unsigned int ReadDword(Field* field, const unsigned int& defaultValue);
    ListResult* GetListPtrById(ListResult* out, unsigned int id);
};

class GenericRef {
public:
    Block* block;
    unsigned int offset;
    int unk8;
    unsigned int unkC;

    StructReader* GetStructReader(StructReader* out);
};
}

namespace Math {
struct Vector4f { float x, y, z, w; };
}

namespace GraphicsStructures {
struct AgeMapKey {
    float percentLifeElapsed;
    float inverseGapFromPrevious;
    Math::Vector4f color;
    float scaleX;
    float scaleY;
};

class GraphicsStructures {
public:
    char pad0[0x10];
    std::vector<unsigned int> unk10;

    bool ReadNodeAgeMaps(Gff4::StructReader* reader, void* unused, ECBase::ECDynArray<AgeMapKey>* ages);
    bool ReadAgeMapElement(Gff4::StructReader* reader, AgeMapKey* element);
};

// FUNCTION: 0x0058EB90
bool GraphicsStructures::ReadNodeAgeMaps(Gff4::StructReader* reader, void* unused, ECBase::ECDynArray<AgeMapKey>* ages)
{
    unsigned int value = 9;
    std::vector<unsigned int>* stack = &unk10;
    stack->push_back(value);

    value = 0;
    union {
        Gff4::TemplateView nodeView;
        Gff4::StructReader elementReader;
    };
    Gff4::Field* field = reader->GetTemplateView(&nodeView)->FindFieldById(0x1797);
    unsigned int keyCount = reader->ReadDword(field, value);
    ages->resize(keyCount);

    Gff4::ListResult list;
    reader->GetListPtrById(&list, 0x1b57);
    unsigned int entryCount;
    if (list.header)
        static_cast<volatile unsigned int&>(entryCount) = *list.header;
    else
        static_cast<volatile unsigned int&>(entryCount) = 0;

    struct Entry {
        unsigned short typeIndex;
        unsigned short flags;
        int dataOffset;
    };
    unsigned int i = 0;
    if (entryCount > 0) {
        const Entry* entry = reinterpret_cast<const Entry*>(list.header + 1);
        do {
            int dataOffset = entry->dataOffset;
            _ReadBarrier();
            Gff4::GenericRef ref;
            ref.block = list.block;
            ref.offset = list.imageSize;
            ref.unk8 = dataOffset;
            ref.unkC = entry->typeIndex;

            ref.GetStructReader(&elementReader);
            Gff4::TemplateView view;
            if (elementReader.GetTemplateView(&view)->GetLabel() == 'lema') {
                unsigned int size = ages->size();
                AgeMapKey* element;
                if (i < size)
                    element = &(*ages)[i];
                else
                    element = &ECBase::ECDynArray<AgeMapKey>::s_default;
                ReadAgeMapElement(&elementReader, element);
            }
            ++entry;
            ++i;
        } while (i < entryCount);
    }

    if ((stack->first == 0 ? 0 : (unsigned int)(stack->last - stack->first)) != 0)
        stack->last = stack->last - 1;
    return true;
}
}
