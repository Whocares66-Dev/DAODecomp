// The original translation unit of the object 0x00A2A3F0..0x00A2C4F0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Endian.h"
#include "Gff4/Field.h"
#include "Gff4/FlatFile.h"
#include "Gff4/FlatRef.h"

// GFF4 primitive field type codes (low 16 bits of a type word).
namespace
{
enum FieldTypeCode
{
    kFieldTypeUint8 = 0,
    kFieldTypeSint8 = 1,
    kFieldTypeUint16 = 2,
    kFieldTypeSint16 = 3,
    kFieldTypeUint32 = 4,
    kFieldTypeSint32 = 5,
    kFieldTypeUint64 = 6,
    kFieldTypeSint64 = 7,
    kFieldTypeFloat32 = 8,
    kFieldTypeFloat64 = 9,
    kFieldTypeVector3f = 10,
    kFieldTypeVector4f = 12,
    kFieldTypeQuaternionf = 13,
    kFieldTypeString = 14,
    kFieldTypeColor4f = 15,
    kFieldTypeMatrix4x4f = 16,
    kFieldTypeTlkString = 17
};
} // namespace

namespace Gff4
{
void __cdecl SwapMatrix4x4fArray(void *data, int count);
} // namespace Gff4

void __cdecl _invalid_parameter_noinfo();

#include <wchar.h>
#include "Gff4/TypeWord.h"
#include <algorithm>
#include <new>
#include <string.h>

namespace Gff4
{
static __forceinline void InitializeField(Field &field, unsigned int id, unsigned int type, unsigned int offset)
{
    memset(&field, 0, sizeof(field));
    field.label = id;
    field.typeWord = type;
    field.offset = offset;
}

} // namespace Gff4

static __forceinline void InitializeField(Gff4::Field &field, unsigned int id, unsigned int type, unsigned int offset)
{
    memset(&field, 0, sizeof(field));
    field.label = id;
    field.typeWord = type;
    field.offset = offset;
}

namespace Gff4
{
static __forceinline int AddUniqueTemplate(ECBase::ECDynArray<Template> &templates, const Template &sorted)
{
    int idx = templates.IndexOf(sorted);
    if (idx == -1)
    {
        idx = templates.size();
        templates.push_back(sorted);
    }
    return idx;
}

} // namespace Gff4

int dao_emit_FlatFile_AddString(Gff4::FlatFile *f, void *name);

#include <vector>
#include <list>
#include <map>
#include <set>
#include <deque>
#include <string>
#include <memory>
#include <utility>
#include <hash_map>
#include "Gff4/ImageView.h"
#include "Gff4/StructReader.h"
#include "Gff4/TemplateView.h"

// The bit vector constructs its word storage out of line at 0x00A2B430.
template __declspec(noinline) std::vector<unsigned int>::vector(size_type, const unsigned int &);

namespace Gff4
{
unsigned int __cdecl GetPrimitiveSize(unsigned int type);

void __cdecl SwapPrimitiveArray(unsigned int type, void *data, int count);

void __cdecl SwapStructEndian(ImageView image, TypeWord type, unsigned int offset, std::vector<bool> &visited);

void SwapImageEndian(void *image, unsigned int size);

} // namespace Gff4

namespace
{
inline unsigned int *FieldAt(const Gff4::ImageView &image, unsigned int offset)
{
    return reinterpret_cast<unsigned int *>(static_cast<char *>(image.data) +
                                            static_cast<Gff4::ImageHeader *>(image.data)->dataBase + offset);
}

inline unsigned int *DataAt(const Gff4::ImageView &image, unsigned int offset)
{
    int dataBase = static_cast<Gff4::ImageHeader *>(image.data)->dataBase;
    return reinterpret_cast<unsigned int *>(static_cast<char *>(image.data) + dataBase + offset);
}

} // namespace

// FUNCTION: 0x00A2A3F0
void *Gff4::FlatRef::Set(FlatFile *file, unsigned int index, unsigned int offset)
{
    this->file = file;
    this->index = index;
    this->dataOffsetPtr = reinterpret_cast<unsigned char *>(offset);
    return this;
}

// FUNCTION: 0x00A2A410
Gff4::FlatRef *Gff4::FlatFile::GetRootRef(FlatRef *out)
{
    out->Set(this, 0, 0);
    return out;
}

namespace Gff4
{
// FUNCTION: 0x00A2A430
void __cdecl SwapPrimitiveArray(unsigned int type, void *data, int count)
{
    switch (type)
    {
    case kFieldTypeUint16:
        Endian::SwapUInt16Array(data, count);
        return;
    case kFieldTypeSint16:
        Endian::SwapWordArray(data, count);
        return;
    case kFieldTypeUint32:
        Endian::SwapUInt32Array(data, count);
        return;
    case kFieldTypeSint32:
        Endian::SwapDWordArray(data, count);
        return;
    case kFieldTypeUint64:
        Endian::SwapUInt64Array(data, count);
        return;
    case kFieldTypeSint64:
        Endian::SwapQWordArray(data, count);
        return;
    case kFieldTypeFloat32:
        Endian::SwapFloatArray(data, count);
        return;
    case kFieldTypeFloat64:
        Endian::SwapDoubleArray(data, count);
        return;
    case kFieldTypeVector3f:
        Endian::SwapVector3Array(data, count);
        return;
    case kFieldTypeVector4f:
        Endian::SwapVector4Array(data, count);
        return;
    case kFieldTypeQuaternionf:
        Endian::SwapVector4Array(data, count);
        return;
    case kFieldTypeColor4f:
        Endian::SwapColorArray(data, count);
        return;
    case kFieldTypeMatrix4x4f:
        SwapMatrix4x4fArray(data, count);
        return;
    case kFieldTypeString:
        Endian::SwapUInt32Array(data, count);
        return;
    case kFieldTypeTlkString:
        Endian::SwapUInt32Array(data, count * 2);
        return;
    }
}

} // namespace Gff4

// FUNCTION: 0x00A2A5B0
void Gff4::Field::SwapEndian()
{
    void *p = this;
    int n = 3;
    do
    {
        Endian::SwapUInt32(p);
        p = (char *)p + 4;
        n = n - 1;
    } while (n != 0);
}

// FUNCTION: 0x00A2A5E0
std::pair<Gff4::FlatFile *, unsigned> Gff4::FlatFile::GetBlockRef(unsigned offset)
{
    return std::pair<FlatFile *, unsigned>(this, offset);
}

// From src/Resources/0x00A2A5F0_Gff4_FlatRef_GetFieldRef.cpp
// FUNCTION: 0x00A2A5F0
void *Gff4::FlatRef::GetFieldRef(void *out, void *field)
{
    if (field)
    {
        FieldRef *f = (FieldRef *)field;
        unsigned int off = f->offset + dataOffset;
        ((FlatRef *)out)->Set(file, f->index, off);
        return out;
    }
    *(int *)out = 0;
    return out;
}

// FUNCTION: 0x00A2A630
bool Gff4::FlatFile::FieldAlignmentGreater(const Field &a, const Field &b)
{
    unsigned int alignA = GetTypeAlignment(TypeWord(a.typeWord));
    unsigned int alignB = GetTypeAlignment(TypeWord(b.typeWord));
    return alignB < alignA;
}

// From src/Resources/0x00A2A9C0_Gff4_FlatRef_GetDataPtr.cpp
// FUNCTION: 0x00A2A9C0
void *Gff4::FlatRef::GetDataPtr()
{
    return dataOffsetPtr + (unsigned int)file->data.GetData();
}

// From src/Resources/0x00A2AA10_Gff4_FlatRef_GetFieldPtr.cpp
// FUNCTION: 0x00A2AA10
void *Gff4::FlatRef::GetFieldPtr(void *field)
{
    int off = ((Field *)field)->offset;
    return (char *)GetDataPtr() + off;
}

// From src/Resources/0x00A2AA30_Gff4_FlatRef_SetOffsetField.cpp
// FUNCTION: 0x00A2AA30
void Gff4::FlatRef::SetOffsetField(void *field, unsigned int value)
{
    if (field)
    {
        unsigned int flags = ((Field *)field)->typeWord;
        bool a = ((flags >> 0x1d) & 1) != 0;
        if (!a)
        {
            a = ((flags >> 0x1f) & 1) != 0;
            if (!a)
            {
                if ((flags & 0xffff) != 0xe)
                    return;
            }
        }
        if ((flags & 0xffff) == 0xffff)
        {
            unsigned char s = (unsigned char)((flags >> 0x1f) & 1);
            if (!s)
                return;
        }
        unsigned int *p = (unsigned int *)GetFieldPtr(field);
        *p = value;
    }
}

// From src/Resources/0x00A2AA80_Gff4_FlatRef_SetGenericRef.cpp
// FUNCTION: 0x00A2AA80
void Gff4::FlatRef::SetGenericRef(void *field, TypeWord a, unsigned int b)
{
    if (field != 0)
    {
        unsigned int flags = ((unsigned int *)field)[1];
        unsigned char hi = (unsigned char)(flags >> 29);
        if ((hi & 1) != 0)
        {
            if ((flags & 0xffff) == 0xffff)
            {
                unsigned int *p = (unsigned int *)GetFieldPtr(field);
                p[0] = a.value;
                p[1] = b;
            }
        }
    }
}

// From src/Resources/0x00A2AAC0_Gff4_FlatRef_SetStructRefField.cpp
// FUNCTION: 0x00A2AAC0
void Gff4::FlatRef::SetStructRefField(Gff4::FieldRef *field, Gff4::FlatRef *target)
{
    if (field != 0 && field->IsStructRef())
    {
        FlatFile *f = this->file;
        unsigned int base = ((unsigned int *)&f->data)[1];
        if (base == 0 || ((unsigned int *)&f->data)[2] - base == 0)
        {
            base = 0;
        }
        else
        {
            if (base > ((unsigned int *)&f->data)[2])
            {
                _invalid_parameter_noinfo();
            }
            if (!(base < ((unsigned int *)&f->data)[2]))
            {
                _invalid_parameter_noinfo();
            }
        }
        unsigned int off = (unsigned int)target->GetDataPtr() - base;
        unsigned int w = field->flags;
        if (((w << 16) >> 16) == 0xffff)
        {
            TypeWord t(target->offset | 0x40000000);
            this->SetGenericRef(field, t, off);
            return;
        }
        if (FieldRef::Bit30(w) && (unsigned int)(unsigned short)w == target->offset)
        {
            this->SetOffsetField(field, off);
        }
    }
}

// From src/Resources/0x00A2AE90_Gff4_FlatRef_GetTemplateView.cpp
// FUNCTION: 0x00A2AE90
Gff4::TemplateView *Gff4::FlatRef::GetTemplateView(void *out)
{
    file->GetTemplateView(static_cast<TemplateView *>(out), index);
    return static_cast<TemplateView *>(out);
}

// From src/Resources/0x00A2AEB0_Gff4_FlatFile_GetRefAtOffset.cpp
// FUNCTION: 0x00A2AEB0
Gff4::FlatRef *Gff4::FlatFile::GetRefAtOffset(FlatRef *out, unsigned int offset)
{
    // the block's template index is the low word of the type word recorded when
    // it was appended
    out->Set(this, *(unsigned short *)refs.Find(offset), offset);
    return out;
}

// From src/Resources/0x00A2AEE0_Gff4_FlatFile_GetOffsetFirstRefAt.cpp
// FUNCTION: 0x00A2AEE0
void *Gff4::FlatFile::GetOffsetFirstRefAt(void *__restrict out, unsigned int offset)
{
    unsigned int k = *(volatile unsigned int *)&offset;
    offset = k;
    unsigned int *p = refs.Find(offset);
    unsigned int value = *(unsigned short *)p;
    ((unsigned int *)out)[1] = k;
    ((void **)out)[0] = this;
    ((unsigned int *)out)[2] = value;
    return out;
}

// FUNCTION: 0x00A2B020
void __cdecl Gff4::SwapStructEndian(ImageView image, TypeWord type, unsigned int offset, std::vector<bool> &visited)
{
    if (visited[offset])
        return;

    unsigned int *field = FieldAt(image, offset);
    unsigned int target;

    if (static_cast<bool>((type.value >> 31) & 1))
    {
        target = *field;
        TypeWord elementType(type.value & 0x7fffffff);
        Endian::SwapUInt32Array(field, 1);
        if (target != 0xffffffff)
        {
            unsigned int *list = DataAt(image, target);
            unsigned int count = *list;
            if (visited[target])
                return;
            Endian::SwapUInt32Array(list, 1);
            visited[target] = true;

            if (static_cast<bool>((elementType.value >> 29) & 1))
            {
                if ((elementType.value & 0xffff) == 0xffff)
                {
                    for (unsigned int i = 0; i < count; ++i)
                        SwapStructEndian(image, elementType, target + 4 + i * 8, visited);
                }
                else
                {
                    for (unsigned int i = 0; i < count; ++i)
                        SwapStructEndian(image, elementType, target + 4 + i * 4, visited);
                }
            }
            else if (static_cast<bool>((elementType.value >> 30) & 1))
            {
                unsigned int index = elementType.value & 0xffff;
                TemplateView layout;
                unsigned int stride =
                    static_cast<TemplateView *>(image.GetTemplateView(&layout, index))->GetStructSize();
                for (unsigned int i = 0; i < count; ++i)
                    SwapStructEndian(image, elementType, target + 4 + i * stride, visited);
            }
            else
            {
                unsigned int size = GetPrimitiveSize(elementType.value);
                if (size > 1)
                {
                    for (unsigned int i = 0; i < count; ++i)
                        SwapStructEndian(image, elementType, target + 4 + i * size, visited);
                }
            }
        }
    }
    else if (static_cast<bool>((type.value >> 29) & 1))
    {
        TypeWord targetType(type);
        unsigned int *value;
        unsigned int valueOffset;
        if ((type.value & 0xffff) == 0xffff)
        {
            targetType.value = *field;
            value = field + 1;
            valueOffset = offset + 4;
            Endian::SwapUInt32Array(field, 1);
        }
        else
        {
            valueOffset = offset;
            targetType.value &= 0xdfffffff;
            value = field;
        }
        if (!static_cast<bool>((targetType.value >> 30) & 1) && (targetType.value & 0xffff) == 0xe)
        {
            SwapStructEndian(image, TypeWord(0xe), valueOffset, visited);
        }
        else
        {
            unsigned int targetOffset = *value;
            Endian::SwapUInt32Array(value, 1);
            if (targetOffset != 0xffffffff)
                SwapStructEndian(image, targetType, targetOffset, visited);
        }
    }
    else if (static_cast<bool>((type.value >> 30) & 1))
    {
        StructReader reader(image.data, image.size, type.value & 0xffff, field);
        TemplateView layout = reader.GetTemplateView();
        for (unsigned int i = 0; i < static_cast<unsigned int>(layout.GetFieldCount()); ++i)
        {
            Field *member = static_cast<Field *>(layout.GetFieldByIndex(i));
            unsigned int memberOffset = member->offset + offset;
            SwapStructEndian(image, TypeWord(member->typeWord), memberOffset, visited);
        }
    }
    else if ((type.value & 0xffff) == 0xe)
    {
        target = *field;
        Endian::SwapUInt32Array(field, 1);
        if (target != 0xffffffff && !visited[target])
        {
            unsigned int *text = DataAt(image, target);
            Endian::SwapUInt16Array(text + 1, *text);
            Endian::SwapUInt32Array(text, 1);
            visited[target] = true;
        }
    }
    else if ((type.value & 0xffff) == 0x11)
    {
        Endian::SwapUInt32Array(field, 1);
        if (field[1] != 0)
            SwapStructEndian(image, TypeWord(0xe), offset + 4, visited);
    }
    else if (GetPrimitiveSize(type.value) > 1)
    {
        SwapPrimitiveArray(type.value, field, 1);
    }

    visited[offset] = true;
}

// FUNCTION: 0x00A2B720
Gff4::Template Gff4::File::MakeSortedStruct(Template def)
{
    std::sort(def.fields.begin(), def.fields.end(), (bool (*)(const Field &, const Field &))Field::LabelLess);
    if (!def.structSize)
        def.structSize = 1;
    return def;
}

// FUNCTION: 0x00A2B800
unsigned int Gff4::FlatFile::AppendData(unsigned int elementSize, unsigned int elementAlignment, const void *source,
                                        bool hasCount, int count)
{
    ECBase::ECDynArray<unsigned char> &bytes = data;
    unsigned int padding = 0;
    unsigned int start = bytes.size();
    padding = 0;
    unsigned int countSize = 0;
    unsigned int payloadSize = elementSize;
    if (hasCount)
    {
        padding = (0u - start) & (sizeof(count) - 1);
        countSize = sizeof(count);
        alignment = countSize < alignment ? alignment : countSize;
        payloadSize = elementSize * count;
    }

    padding += (elementAlignment - (start + countSize + padding) % elementAlignment) % elementAlignment;
    alignment = alignment > elementAlignment ? alignment : elementAlignment;
    bytes.resize(bytes.size() + payloadSize + countSize + padding, 0xff);

    unsigned int offset = start + padding;
    unsigned char *destination = bytes.Begin() + offset;
    if (hasCount)
    {
        memcpy(destination, &count, sizeof(count));
        destination += sizeof(count);
    }
    if (source)
        memcpy(destination, source, payloadSize);
    return offset;
}

// FUNCTION: 0x00A2B900
void Gff4::SwapImageEndian(void *image, unsigned int size)
{
    ImageView view(image, size);
    int dataBase = static_cast<ImageHeader *>(view.data)->dataBase;
    unsigned int dataSize = view.size - dataBase;
    std::vector<bool> visited(dataSize);
    SwapStructEndian(view, TypeWord(0x40000000), 0, visited);

    ImageHeader *header = static_cast<ImageHeader *>(view.data);
    for (unsigned int templateIndex = 0; templateIndex < header->words[5]; ++templateIndex)
    {
        TemplateView layout;
        view.GetTemplateView(&layout, templateIndex);
        for (unsigned int fieldIndex = 0; fieldIndex < static_cast<unsigned int>(layout.GetFieldCount()); ++fieldIndex)
        {
            static_cast<Field *>(layout.GetFieldByIndex(fieldIndex))->SwapEndian();
        }

        TemplateRecord *record = layout.record;
        Endian::SwapUInt32(&record->fieldCount);
        Endian::SwapUInt32(&record->fieldOffset);
        Endian::SwapUInt32(&record->structSize);
    }

    Endian::SwapUInt32(&header->words[5]);
    Endian::SwapUInt32(&header->dataBase);
}

// FUNCTION: 0x00A2BB00
Gff4::Template Gff4::FlatFile::MakeAlignedStruct(Template value)
{
    std::sort(value.fields.begin(), value.fields.end(), FieldAlignmentOrder(this));

    unsigned total = 0;
    unsigned i = 0;
    if (value.fieldCount > 0)
    {
        do
        {
            Field &field = value.fields[i];
            unsigned alignment = GetTypeAlignment(reinterpret_cast<const TypeWord &>(field.typeWord));
            total += (alignment - total % alignment) % alignment;
            field.offset = total;
            total += GetTypeSize(reinterpret_cast<const TypeWord &>(field.typeWord));
            ++i;
        } while (i < value.fieldCount);
    }

    if (value.fieldCount)
    {
        Field &firstField = value.fields[0];
        unsigned alignment = GetTypeAlignment(reinterpret_cast<const TypeWord &>(firstField.typeWord));
        total += (alignment - total % alignment) % alignment;
    }

    const Field *data = value.fields.GetData();
    TemplateView view;
    view.imageBase = 0;
    view.imageSize = 0;
    view.record = (TemplateRecord *)&value;
    view.fields = const_cast<Field *>(data);

    Template result;
    ECBase::ECDynArray<Field> &fields = result.fields;
    result.templateId = view.GetLabel();
    result.structSize = total;
    for (unsigned i = 0; i < (unsigned)view.GetFieldCount(); ++i)
    {
        Field *source = (Field *)view.GetFieldByIndex(i);
        Field field;
        InitializeField(field, source->label, source->typeWord, source->offset);
        fields.push_back(field);
        result.fieldCount = result.fields.size();
    }
    return result;
}

// From src/Resources/0x00A2BD90_Gff4_File_AllocStruct.cpp
// FUNCTION: 0x00A2BD90
unsigned int Gff4::FlatFile::AllocStruct(unsigned int templateIndex, const void *data)
{
    TemplateView view;
    GetTemplateView(&view, templateIndex);
    unsigned int size = view.GetStructSize();
    unsigned int alignment = GetStructAlignment(&view);
    unsigned int r = AppendData(size, alignment, data, false, 0);
    refs.insert(RefMap::value_type(r, templateIndex | 0x40000000));
    return r;
}

// From src/Resources/0x00A2BE00_Gff4_File_AllocStructArray.cpp
// FUNCTION: 0x00A2BE00
unsigned int Gff4::FlatFile::AllocStructArray(unsigned int templateIndex, int count, const void *data)
{
    if (count == 0)
    {
        return 0xffffffff;
    }
    TemplateView view;
    GetTemplateView(&view, templateIndex);
    unsigned int size = (unsigned int)view.GetStructSize();
    unsigned int alignment = GetStructAlignment(&view);
    unsigned int r = AppendData(size, alignment, data, true, count);
    refs.insert(RefMap::value_type(r, templateIndex | 0xc0000000));
    return r;
}

// From src/Resources/0x00A2BE90_Gff4_File_AddDwordArray.cpp
// FUNCTION: 0x00A2BE90
int Gff4::FlatFile::AddDwordArray(unsigned int typeId, unsigned int count, void *data)
{
    if (count == 0)
    {
        return -1;
    }
    unsigned int r = AppendData(4, 4, data, true, count);
    refs.insert(RefMap::value_type(r, typeId | 0xe0000000));
    return r;
}

// From src/Resources/0x00A2BEF0_Gff4_File_AddCountedBlock.cpp
// FUNCTION: 0x00A2BEF0
int Gff4::FlatFile::AddCountedBlock(int count, const void *data)
{
    if (count == 0)
        return -1;
    unsigned int r = AppendData(8, 4, data, true, count);
    refs.insert(RefMap::value_type(r, 0xa000ffff));
    return r;
}

// FUNCTION: 0x00A2BA50 ECBase::ECDynArray<unsigned char>::Clear
template void ECBase::ECDynArray<unsigned char>::Clear(bool);

// FUNCTION: 0x00A2BF50
void Gff4::FlatFile::BuildImage(unsigned int platform, unsigned char **outData, int *outSize)
{
    union {
        unsigned char bytes[2];
        unsigned short val;
    } endianTest;
    endianTest.bytes[0] = 1;
    endianTest.bytes[1] = 0;
    bool hostLittleEndian = (endianTest.val == 1);
    bool targetLittleEndian;
    switch (platform)
    {
    case 0x20204350:
        targetLittleEndian = true;
        break;
    case 0x20335350:
    case 0x30363358:
        targetLittleEndian = false;
        break;
    default:
        targetLittleEndian = hostLittleEndian;
        break;
    }
    bool needSwap = (hostLittleEndian != targetLittleEndian);

    image.Clear(false);

    unsigned int numTemplates = (unsigned int)templates.size();
    int totalFields = 0;
    for (unsigned int i = 0; i < numTemplates; ++i)
    {
        TemplateView view;
        totalFields += GetTemplateView(&view, i)->GetFieldCount();
    }

    unsigned int headerSize = numTemplates * 0x10 + 0x1c + totalFields * 0xc;
    unsigned int alignPad = (alignment - headerSize % alignment) % alignment;
    unsigned int alignedHeaderSize = alignPad + headerSize;

    image.resize(data.size() + alignPad + headerSize, 0xff);
    unsigned char *imgPtr = const_cast<unsigned char *>(image.GetData());

    head.structCount = (unsigned int)templates.size();
    head.dataOffset = alignedHeaderSize;
    head.platform = platform;
    memcpy(imgPtr, &head, sizeof(head));

    TemplateRecord *tmplOut = (TemplateRecord *)(imgPtr + 0x1c);
    Field *fieldOut = (Field *)(imgPtr + 0x1c + numTemplates * 0x10);
    for (unsigned int i = 0; i < numTemplates; ++i)
    {
        TemplateView view;
        GetTemplateView(&view, i);
        *tmplOut = *view.record;
        tmplOut->fieldOffset = (unsigned int)((unsigned char *)fieldOut - imgPtr);
        unsigned int fc = (unsigned int)view.GetFieldCount();
        for (unsigned int j = 0; j < fc; ++j)
        {
            *fieldOut = *static_cast<const Field *>(view.GetFieldByIndex(j));
            ++fieldOut;
        }
        ++tmplOut;
    }

    unsigned int dataSize = (unsigned int)data.size();
    memcpy(imgPtr + alignedHeaderSize, data.GetData(), dataSize);

    if (needSwap)
    {
        unsigned int imageSize = (unsigned int)image.size();
        SwapImageEndian(const_cast<unsigned char *>(image.GetData()), imageSize);
    }

    *outData = const_cast<unsigned char *>(image.GetData());
    *outSize = (int)image.size();
}

// FUNCTION: 0x00A2C240
int Gff4::FlatFile::Reset(const Template &root)
{
    templates[0] = MakeSortedStruct(root);
    data.Clear(false);
    image.Clear(false);
    refs.clear();
    strings.map.clear();
    TemplateView view;
    unsigned int align = GetStructAlignment(GetTemplateView(&view, 0));
    AppendData(templates[0].structSize, align, 0, false, 0);
    return 0;
}

typedef Gff4::FlatFile::RefMap::Base OffsetTable;

template __declspec(noinline) OffsetTable::hash_map(const key_compare &, const allocator_type &);

template <>
__forceinline ECBase::
    ECHashMap<unsigned int, unsigned int, stdext::hash_compare<unsigned int, std::less<unsigned int> > >::ECHashMap(
        const unsigned int &key, const unsigned int &value)
    : Base(Base::key_compare(), Base::allocator_type()), defaultKey(key), defaultValue(value)
{
}

// FUNCTION: 0x00A2C3C0
Gff4::FlatFile::FlatFile(unsigned int fileType, unsigned int fileVersion)
    : File(File::EmptyHeader()), data(0), refs(0, 0), image(0), strings(0)
{
    head.magic = 0x20464647;
    head.version = 0x302e3456;
    head.fileType = fileType;
    head.fileVersion = fileVersion;
    Template value;
    value.structSize = -1;
    templates.push_back(value);
    alignment = 1;
}
