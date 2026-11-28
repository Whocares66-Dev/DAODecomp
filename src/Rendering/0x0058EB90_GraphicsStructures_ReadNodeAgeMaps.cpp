#include <intrin.h>
#include "GraphicsStructures/AgeMapKey.h" // verified class header (tools/adopt.py)
#include "Gff4/TemplateView.h"            // verified class header (tools/adopt.py)
// StructReader.h carries a minimal TemplateView declaration; keep it distinct
// from the complete TemplateView header used by this translation unit.
#include "Gff4/StructReader.h" // verified class header (tools/adopt.py)
#pragma intrinsic(_ReadBarrier)

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std
{
template <class T> class vector
{
  public:
    int unk0;
    T *first;
    T *last;
    T *end;

    void push_back(const T &value);
    void resize(unsigned int count);

    __forceinline unsigned int size() const
    {
        return first ? last - first : 0;
    }

    __forceinline T &operator[](unsigned int i)
    {
        if (i >= size())
            _invalid_parameter_noinfo();
        return first[i];
    }
};
} // namespace std

namespace ECBase
{
template <class T> class ECDynArray : public std::vector<T>
{
  public:
    static T s_default;
};
} // namespace ECBase

namespace Gff4
{
class Block;
struct Field;

struct ListResult
{
    const unsigned int *header;
    Block *block;
    unsigned int imageSize;
};

class GenericRef
{
  public:
    Block *block;
    unsigned int offset;
    int unk8;
    unsigned int unkC;

    StructReader *GetStructReader(StructReader *out);
};
} // namespace Gff4

namespace Math
{
}

namespace GraphicsStructures
{

class GraphicsStructures
{
  public:
    char pad0[0x10];
    std::vector<unsigned int> unk10;

    bool ReadNodeAgeMaps(Gff4::StructReader *reader, void *unused, ECBase::ECDynArray<AgeMapKey> *ages);
    bool ReadAgeMapElement(Gff4::StructReader *reader, AgeMapKey *element);
};

// FUNCTION: 0x0058EB90
bool GraphicsStructures::ReadNodeAgeMaps(Gff4::StructReader *reader, void *unused, ECBase::ECDynArray<AgeMapKey> *ages)
{
    unsigned int value = 9;
    std::vector<unsigned int> *stack = &unk10;
    stack->push_back(value);

    value = 0;
    Gff4::TemplateView nodeView;
    Gff4::StructReader &elementReader = *reinterpret_cast<Gff4::StructReader *>(&nodeView);
    unsigned int *field = reinterpret_cast<unsigned int *>(
        reinterpret_cast<Gff4::TemplateView *>(reader->GetTemplateView(&nodeView))->FindFieldById(0x1797));
    unsigned int keyCount = reader->ReadDword(field, &value);
    ages->resize(keyCount);

    Gff4::ListResult list;
    reader->GetListPtrById(&list, 0x1b57);
    unsigned int entryCount;
    if (list.header)
        static_cast<volatile unsigned int &>(entryCount) = *list.header;
    else
        static_cast<volatile unsigned int &>(entryCount) = 0;

    struct Entry
    {
        unsigned short typeIndex;
        unsigned short flags;
        int dataOffset;
    };
    unsigned int i = 0;
    if (entryCount > 0)
    {
        const Entry *entry = reinterpret_cast<const Entry *>(list.header + 1);
        do
        {
            int dataOffset = entry->dataOffset;
            _ReadBarrier();
            Gff4::GenericRef ref;
            ref.block = list.block;
            ref.offset = list.imageSize;
            ref.unk8 = dataOffset;
            ref.unkC = entry->typeIndex;

            ref.GetStructReader(&elementReader);
            Gff4::TemplateView view;
            if (reinterpret_cast<Gff4::TemplateView *>(elementReader.GetTemplateView(&view))->GetLabel() == 'lema')
            {
                unsigned int size = ages->size();
                AgeMapKey *element;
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
} // namespace GraphicsStructures
