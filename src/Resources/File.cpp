// The original translation unit of the object 0x004D92C0..0x004DF4E0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadBarrier, _ReadWriteBarrier)
#include <algorithm>
#include <string.h>
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "ECMemory/Pools.h"
#include "Gff4/Field.h"
#include "Gff4/Template.h"
#include "Gff4/TypeWord.h"
#include "Gff4/Block.h"
#include "Gff4/TemplateView.h"
#include "Gff4/File.h"
#include "Gff4/RootedFile.h"
#include "Gff4/ImageView.h"
#include "Gff4/BlockRef.h"
#include "Map.h"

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
unsigned int __cdecl GetPrimitiveAlignment(unsigned int type);
unsigned int __cdecl GetPrimitiveSize(unsigned int type);

// Matches Gff4::operator==(const Field &, const Field &) at 0x004D5190 (50B).
inline __declspec(noinline) bool FieldEquals(const Field &a, const Field &b)
{
    return (a.offset == b.offset) & (a.typeWord == b.typeWord) & (a.label == b.label);
}
} // namespace Gff4

// Matches std::_Mismatch<const Gff4::Field *, const Gff4::Field *> at 0x004D94E0 (56B).
template <>
inline __declspec(noinline) std::pair<const Gff4::Field *, const Gff4::Field *> __cdecl std::_Mismatch<
    const Gff4::Field *, const Gff4::Field *, std::forward_iterator_tag>(const Gff4::Field *_First1,
                                                                         const Gff4::Field *_Last1,
                                                                         const Gff4::Field *_First2,
                                                                         std::forward_iterator_tag,
                                                                         std::_Range_checked_iterator_tag)
{
    for (; _First1 != _Last1 && Gff4::FieldEquals(*_First1, *_First2);)
        ++_First1, ++_First2;
    return std::pair<const Gff4::Field *, const Gff4::Field *>(_First1, _First2);
}

extern const unsigned int DAT_00AF0F9C = 0xFFFFFFFFU;

namespace
{
typedef Map<unsigned int, Gff4::Block *> BlockMap;

}

static __forceinline unsigned int ReadOffsetAt(Gff4::Block *block, unsigned int key)
{
    return block->ReadUint32Checked(key, Gff4::TypeWord(4));
}

// the template's index, appended when no equal one is there
static __forceinline unsigned int FindOrAppendTemplate(ECBase::ECDynArray<Gff4::Template> &templates,
                                                       const Gff4::Template *built)
{
    unsigned int found = templates.IndexOf(*built);
    if (found == 0xffffffff)
    {
        found = templates.size();
        templates.push_back(*built);
    }
    return found;
}

static __forceinline void InitializeField(Gff4::Field &field, unsigned int id, unsigned int type, unsigned int offset)
{
    memset(&field, 0, sizeof(field));
    field.label = id;
    field.typeWord = type;
    field.offset = offset;
}

template <class T> struct VectorLayout
{
    void *unk0;
    T *first;
    T *last;
    T *end;
};

static __forceinline unsigned int GetFieldOffset(const Gff4::Field *field)
{
    return field->offset;
}

static __forceinline unsigned int GetFieldOffset(const volatile Gff4::Field *field)
{
    return field->offset;
}

static __forceinline unsigned int AddOffset(unsigned int a, unsigned int b)
{
    return a + b;
}

static __forceinline Gff4::File *PrepareListLayout(Gff4::Block *block, unsigned int &size, unsigned int &padding,
                                                   unsigned int &alignment)
{
    Gff4::File *file = block->file;
    alignment = padding = size = 0;
    return file;
}

static __forceinline void SetStructListRef(Gff4::BlockRef *result, Gff4::Block *block, unsigned int offset,
                                           unsigned int type)
{
    result->blockOffset = offset;
    result->block = block;
    result->offset = type;
}

using namespace Gff4;

__forceinline bool IsGff4(const ImageView &view)
{
    return view.data != 0 && view.size > 0x1c && *(const int *)view.data == 0x20464647 &&
           ((const int *)view.data)[1] == 0x302e3456;
}

// SAMEUNIT: 0x00474E10
inline __declspec(noinline) void Gff4::Block::WriteUint32(unsigned int offset, const unsigned int *value)
{
    *(unsigned int *)((unsigned char *)this->data + offset) = *value;
}

static __forceinline Gff4::TypeWord ElementType(const unsigned int &bits)
{
    return Gff4::TypeWord(bits);
}

static __forceinline Gff4::TypeWord ElementType(const Gff4::TypeWord &list)
{
    return Gff4::TypeWord(list.value & 0x7fffffff);
}

// FUNCTION: 0x004D92C0
unsigned int __cdecl Gff4::GetPrimitiveSize(unsigned int type)
{
    switch (type)
    {
    case kFieldTypeUint8:
        return 1;
    case kFieldTypeSint8:
        return 1;
    case kFieldTypeUint16:
        return 2;
    case kFieldTypeSint16:
        return 2;
    case kFieldTypeUint64:
        return 8;
    case kFieldTypeSint64:
        return 8;
    case kFieldTypeFloat64:
        return 8;
    case kFieldTypeTlkString:
        return 8;
    case kFieldTypeVector3f:
        return 0x10;
    case kFieldTypeVector4f:
        return 0x10;
    case kFieldTypeQuaternionf:
        return 0x10;
    case kFieldTypeColor4f:
        return 0x10;
    case kFieldTypeMatrix4x4f:
        return 0x40;
    default:
        return 4;
    }
}

namespace Gff4
{
// FUNCTION: 0x004D9340
unsigned int __cdecl GetPrimitiveAlignment(unsigned int type)
{
    switch (type)
    {
    case kFieldTypeUint8:
        return 1;
    case kFieldTypeSint8:
        return 1;
    case kFieldTypeUint16:
        return 2;
    case kFieldTypeSint16:
        return 2;
    case kFieldTypeUint32:
        return 4;
    case kFieldTypeSint32:
        return 4;
    case kFieldTypeUint64:
        return 8;
    case kFieldTypeSint64:
        return 8;
    case kFieldTypeFloat32:
        return 4;
    case kFieldTypeFloat64:
        return 8;
    case kFieldTypeVector3f:
        return 16;
    case 11:
        return 4;
    case kFieldTypeVector4f:
        return 16;
    case kFieldTypeQuaternionf:
        return 16;
    case kFieldTypeString:
        return 4;
    case kFieldTypeColor4f:
        return 16;
    case kFieldTypeMatrix4x4f:
        return 16;
    case kFieldTypeTlkString:
        return 4;
    }
    return 4;
}

} // namespace Gff4

// FUNCTION: 0x004D9450
Gff4::Block::Block(File *file, unsigned int typeWord, void *data, unsigned int size, unsigned int count)
{
    this->file = file;
    this->typeWord = typeWord;
    this->data = data;
    this->size = size;
    this->buffer = (void *)count;
    this->children = 0;
}

// From src/Resources/0x004D9480_Gff4_TypeWord_IsGenericReference.cpp
// FUNCTION: 0x004D9480
inline __declspec(noinline) int Gff4::TypeWord::IsGenericReference() const
{
    bool flag = ((value >> 0x1d) & 1) != 0;
    unsigned int lo = value & 0xffff;
    if (flag)
    {
        if (lo == 0xffff)
        {
            return 1;
        }
    }
    return 0;
}

// From src/Resources/0x004D9680_Gff4_Field_LabelLess.cpp
// FUNCTION: 0x004D9680
bool __cdecl Gff4::Field::LabelLess(const Field &a, const Field &b)
{
    return a.label < b.label;
}

// FUNCTION: 0x004D96A0
unsigned int Gff4::File::GetStructAlignment(void *view)
{
    Gff4::TemplateView *v = (Gff4::TemplateView *)view;
    unsigned int count = (unsigned int)v->GetFieldCount();
    if (count != 0)
    {
        unsigned int index = 0;
        while (index < count)
        {
            int *field = (int *)v->GetFieldByIndex((int)index);
            if (field[2] == 0)
            {
                return GetTypeAlignment(Gff4::TypeWord((unsigned int)field[1]));
            }
            index = index + 1;
        }
    }
    return 1;
}

// FUNCTION: 0x004D9820
void Gff4::File::SetFileTypeAndVersion(int type, int version)
{
    head.SetFileTypeAndVersion(type, version);
}

// FUNCTION: 0x004D9830
void Gff4::File::SetPlatform(int platform)
{
    head.SetPlatform(platform);
}

struct BlockChildMap : Map<unsigned int, Gff4::Block *>
{
    __declspec(noinline) void BeginInto(Iterator &first) const;

    __declspec(noinline) Iterator Erase(Iterator &current)
    {
        Iterator next;
        if (current.valid)
        {
            current.valid = false;
            next.it = entries.erase(current.it);
            if (next.it != entries.end())
                next.valid = true;
        }
        return next;
    }
};

// FUNCTION: 0x004D9840
inline __declspec(noinline) void BlockChildMap::BeginInto(Iterator &first) const
{
    if (entries.size() == 0)
    {
        first.valid = false;
    }
    else
    {
        first.it = const_cast<Tree &>(entries).begin();
        first.valid = true;
    }
}

// From src/Resources/0x004D9CF0_Gff4_Template_GetView.cpp
// FUNCTION: 0x004D9CF0
Gff4::View Gff4::Template::GetView() const
{
    const std::vector<FieldEntry> &v = reinterpret_cast<const std::vector<FieldEntry> &>(fields);
    return View(this, v.size() != 0 ? &*v.begin() : 0);
}

// FUNCTION: 0x004D9D50
Gff4::TemplateView *Gff4::File::GetTemplateView(TemplateView *out, unsigned int index)
{
    View result = templates[index].GetView();
    memcpy(out, &result, sizeof(result));
    return out;
}

// FUNCTION: 0x004D9DB0
bool Gff4::Block::FindChild(unsigned int offset, Block **child)
{
    Block *result = 0;
    if (children)
    {
        Map<unsigned int, Block *>::Iterator i = static_cast<Map<unsigned int, Block *> *>(children)->TryFind(offset);
        if (i.valid)
            result = i.it->second;
    }
    *child = result;
    return result != 0;
}

// FUNCTION: 0x004D9E10
bool Gff4::Block::FindChild(unsigned int offset, const Block **child) const
{
    const Block *result = 0;
    if (children)
    {
        typedef Map<unsigned int, Block *> ChildMap;
        ChildMap::Iterator found((ChildMap::Iterator::UninitTag()));
        found = static_cast<ChildMap *>(children)->TryFind(offset);
        if (found.valid)
        {
            result = found.it->second;
        }
    }
    *child = result;
    return result != 0;
}

// FUNCTION: 0x004D9E70
bool Gff4::File::StructTypesMatch(File *fileA, TypeWord typeA, File *fileB, TypeWord typeB)
{
    bool result = false;
    do
    {
        unsigned char hiA = (unsigned char)(typeA.value >> 30);
        if ((hiA & 1) == 0)
        {
            break;
        }
        unsigned char hiB = (unsigned char)(typeB.value >> 30);
        if ((hiB & 1) == 0)
        {
            break;
        }
        if (((typeA.value & 0xffff) != 0) || ((typeB.value & 0xffff) != 0))
        {
            Gff4::TemplateView a;
            Gff4::TemplateView b;
            fileA->GetTemplateView(&a, typeA.value & 0xffff);
            fileB->GetTemplateView(&b, typeB.value & 0xffff);
            int la = a.GetLabel();
            int lb = b.GetLabel();
            if (la == -1)
            {
                break;
            }
            if (lb == -1)
            {
                break;
            }
            if (la != lb)
            {
                break;
            }
        }
        result = true;
    } while (0);
    return result;
}

// FUNCTION: 0x004D9F10
Gff4::TemplateView *Gff4::File::GetTemplateViewRef(TemplateView *out, unsigned int index)
{
    GetTemplateView(out, index);
    return out;
}

// From src/Resources/0x004D9F30_Gff4_BlockRef_GetStructLabel.cpp
// FUNCTION: 0x004D9F30
unsigned int Gff4::BlockRef::GetStructLabel()
{
    Gff4::TemplateView buf;
    Gff4::File *f = block->file;
    Gff4::TemplateView *v = f->GetTemplateViewRef(&buf, offset);
    return v->GetLabel();
}

// From src/Resources/0x004D9F60_Gff4_BlockRef_GetField.cpp
// FUNCTION: 0x004D9F60
void *Gff4::BlockRef::GetField(unsigned int id)
{
    Gff4::TemplateView buf;
    Gff4::File *file = block->file;
    return file->GetTemplateViewRef(&buf, offset)->FindFieldById(id);
}

// From src/Resources/0x004D9F90_Gff4_BlockRef_HasField.cpp
// FUNCTION: 0x004D9F90
bool Gff4::BlockRef::HasField(unsigned int id)
{
    Gff4::TemplateView buf;
    Gff4::File *f = block->file;
    return f->GetTemplateViewRef(&buf, offset)->FindFieldById(id) != 0;
}

// FUNCTION: 0x004D9FC0
Gff4::BlockRef Gff4::BlockRef::GetStructField(unsigned int fieldId)
{
    TemplateView view;
    Gff4::File *file = block->file;
    Field *field = file->GetTemplateViewRef(&view, offset)->FindFieldById(fieldId);
    if (field)
    {
        fieldId = field->typeWord;
        unsigned char isStruct = (unsigned char)(fieldId >> 30);
        if (isStruct & 1)
        {
            unsigned int fieldOffset = GetFieldOffset(field);
            fieldId &= 0xbfffffff;
            return BlockRef(block, fieldOffset + blockOffset, TypeWord(fieldId));
        }
    }
    return BlockRef(0, 0, TypeWord(0));
}

// From src/Resources/0x004DA040_Gff4_BlockRef_GetStructListField.cpp
// FUNCTION: 0x004DA040
Gff4::BlockRef *Gff4::BlockRef::GetStructListField(BlockRef *out, unsigned int id)
{
    Gff4::TemplateView view;
    Gff4::File *file = block->file;
    Gff4::Field *field =
        (Gff4::Field *)((Gff4::TemplateView *)file->GetTemplateViewRef(&view, offset))->FindFieldById(id);
    if (field != 0)
    {
        unsigned int flags = field->typeWord;
        bool hi = ((flags >> 31) & 1) != 0;
        bool mid = ((flags >> 30) & 1) != 0;
        if (hi && mid)
        {
            ((BlockRef *)out)
                ->BlockRef::BlockRef(block, GetFieldOffset(field) + blockOffset,
                                     TypeWord(field->typeWord & 0x7fffffff));
            return out;
        }
    }
    Gff4::BlockRef *o = (Gff4::BlockRef *)out;
    o->block = 0;
    o->blockOffset = 0;
    o->offset = 0;
    return out;
}

// From src/Resources/0x004DA0C0_Gff4_BlockRef_GetGenericRefField.cpp
// FUNCTION: 0x004DA0C0
Gff4::RefOut Gff4::BlockRef::GetGenericRefField(unsigned int fieldId)
{
    Gff4::TemplateView view;
    Gff4::File *file = block->file;
    Gff4::Field *field =
        (Gff4::Field *)((Gff4::TemplateView *)file->GetTemplateViewRef(&view, offset))->FindFieldById(fieldId);
    if (field != 0)
    {
        unsigned char hi = (unsigned char)(field->typeWord >> 29);
        if ((hi & 1) != 0 && (field->typeWord & 0xffff) == 0xffff)
        {
            return Gff4::RefOut(GetFieldOffset(field) + blockOffset, block);
        }
    }
    return Gff4::RefOut();
}

// From src/Resources/0x004DA130_Gff4_BlockRef_GetGenericListField.cpp
// FUNCTION: 0x004DA130
Gff4::BlockRef *Gff4::BlockRef::GetGenericListField(BlockRef *out, unsigned int id)
{
    Gff4::TemplateView view;
    Gff4::File *file = block->file;
    Gff4::Field *field = static_cast<Gff4::Field *>(file->GetTemplateViewRef(&view, offset)->FindFieldById(id));
    if (field)
    {
        unsigned int fieldOffset = GetFieldOffset(field);
        unsigned int flags = field->typeWord;
        if (((unsigned char)(flags >> 31) & 1) && ((unsigned char)(flags >> 29) & 1) && (flags & 0xffff) == 0xffff)
        {
            out->BlockRef::BlockRef(block, GetFieldOffset(field) + blockOffset, TypeWord(field->typeWord & 0x7fffffff));
            return out;
        }
    }
    out->block = 0;
    out->blockOffset = 0;
    out->offset = 0;
    return out;
}

// From src/Resources/0x004DA1C0_Gff4_BlockRef_GetGenericListElement.cpp
// FUNCTION: 0x004DA1C0
void *Gff4::BlockRef::GetGenericListElement(void *out, unsigned int index)
{
    Gff4::Block *found = 0;
    bool ok = block->FindChild(blockOffset, &found);
    unsigned int *dst = (unsigned int *)out;
    if (ok)
    {
        dst[0] = (unsigned int)found;
        dst[1] = index * 8 + 4;
        return out;
    }
    dst[0] = 0;
    return out;
}

static __forceinline const Gff4::Field *FieldsData(const ECBase::ECDynArray<Gff4::Field> &f)
{
    if (!f.empty())
        return &*f.begin();
    return 0;
}

static __forceinline Gff4::TemplateView MakeTemplateView(Gff4::Template &entry)
{
    Gff4::TemplateView view;
    const std::vector<Gff4::Field> &v = entry.fields;
    view.record = reinterpret_cast<Gff4::TemplateRecord *>(&entry);
    view.fields = const_cast<Gff4::Field *>(v.size() != 0 ? &*v.begin() : 0);
    view.imageBase = 0;
    view.imageSize = 0;
    return view;
}

// FUNCTION: 0x004DA210
unsigned int Gff4::File::ComputeHeaderSize()
{
    unsigned int count = templates.size();
    unsigned int fields = 0;
    for (unsigned int i = 0; i < count; ++i)
    {
        Gff4::TemplateView view = MakeTemplateView(templates[i]);
        fields += view.GetFieldCount();
    }
    unsigned int size = sizeof(FileHeader) + count * sizeof(TemplateRecord) + fields * sizeof(Field);
    unsigned int alignment = 1;
    unsigned int n = templates.size();
    for (unsigned int i = 0; i < n; ++i)
    {
        Gff4::TemplateView view = MakeTemplateView(templates[i]);
        if (alignment <= GetStructAlignment(&view))
        {
            Gff4::TemplateView selected = MakeTemplateView(templates[i]);
            alignment = GetStructAlignment(&selected);
        }
    }
    unsigned int padded = size + (alignment - size % alignment) % alignment;
    head.structCount = templates.size();
    head.dataOffset = padded;
    return padded;
}

// FUNCTION: 0x004DA480
bool Gff4::File::WriteHeader(void *out)
{
    unsigned int count = templates.size();
    *static_cast<FileHeader *>(out) = head;
    char *entry = static_cast<char *>(out) + sizeof(FileHeader);
    char *cursor = static_cast<char *>(out) + sizeof(FileHeader) + count * sizeof(TemplateRecord);
    for (unsigned int i = 0; i < count; ++i)
    {
        TemplateView v = MakeTemplateView(templates[i]);
        memcpy(entry, v.record, sizeof(TemplateRecord));
        int fieldOffset = static_cast<int>(cursor - static_cast<char *>(out));
        memcpy(entry + offsetof(TemplateRecord, fieldOffset), &fieldOffset, sizeof(fieldOffset));
        unsigned int fieldCount = static_cast<unsigned int>(v.GetFieldCount());
        for (unsigned int j = 0; j < fieldCount; ++j)
        {
            memcpy(cursor, v.GetFieldByIndex(j), sizeof(Field));
            cursor += sizeof(Field);
        }
        entry += sizeof(TemplateRecord);
    }
    return true;
}

// FUNCTION: 0x004DA5C0
unsigned int Gff4::File::GetTypeAlignment(TypeWord typeWord)
{
    TemplateView buf;
    unsigned char c31 = (unsigned char)(typeWord.value >> 31);
    if ((c31 & 1) == 0)
    {
        unsigned char c29 = (unsigned char)(typeWord.value >> 29);
        if ((c29 & 1) == 0)
        {
            unsigned char c30 = (unsigned char)(typeWord.value >> 30);
            if ((c30 & 1) != 0)
            {
                void *view = GetTemplateView(&buf, typeWord.value & 0xffff);
                return GetStructAlignment(view);
            }
            return GetPrimitiveAlignment(typeWord.value & 0xffff);
        }
    }
    return 4;
}

// FUNCTION: 0x004DA630
unsigned int Gff4::File::GetTypeSize(TypeWord typeWord)
{
    TemplateView buf;
    unsigned char c31 = (unsigned char)(typeWord.value >> 31);
    if ((c31 & 1) != 0)
    {
        return 4;
    }
    unsigned char c29 = (unsigned char)(typeWord.value >> 29);
    if ((c29 & 1) != 0)
    {
        bool r = (typeWord.value & 0xffff) == 0xffff;
        unsigned int s = r ? 8 : 4;
        return s;
    }
    unsigned short idx = (unsigned short)typeWord.value;
    unsigned char c30 = (unsigned char)(typeWord.value >> 30);
    if ((c30 & 1) != 0)
    {
        return GetTemplateView(&buf, idx)->GetStructSize();
    }
    return GetPrimitiveSize(idx);
}

// FUNCTION: 0x004DA6B0
int Gff4::File::FindTemplateByLabel(unsigned int label)
{
    unsigned int n = templates.size();
    for (unsigned int i = 0; i < n; ++i)
    {
        if (label == (unsigned int)MakeTemplateView(templates[i]).GetLabel())
        {
            return (int)i;
        }
    }
    return -1;
}

// FUNCTION: 0x004DA850 ECBase::ECDynArray<Gff4::Field>::operator==

// FUNCTION: 0x004DA870
bool Gff4::File::TranslateStructType(File *srcFile, TypeWord typeWord, File *dstFile, unsigned int *out)
{
    bool ok = true;
    if ((typeWord.value & 0xffff) == 0)
    {
        *out = typeWord.value;
    }
    else
    {
        TemplateView buf;
        srcFile->GetTemplateView(&buf, typeWord.value & 0xffff);
        unsigned int label = (unsigned int)buf.GetLabel();
        unsigned int r = (unsigned int)dstFile->FindTemplateByLabel(label);
        if (r != 0xffffffff)
        {
            *out = (r & 0xffff) | typeWord.value;
        }
        else
        {
            ok = false;
        }
    }
    return ok;
}

// NewBlock sees these bodies in the same translation unit (0x004D9450 and
// 0x004DA8E0).
Gff4::Block::Block(File *file, TypeWord typeWord, void *data, unsigned int size, unsigned int count)
{
    this->file = file;
    this->typeWord = typeWord.value;
    this->data = data;
    this->size = size;
    this->buffer = (void *)count;
    this->children = 0;
}

// FUNCTION: 0x004DA8E0
inline __declspec(noinline) bool Gff4::File::GetTypeLayout(File *file, TypeWord typeWord, unsigned int count,
                                                           unsigned int offset, unsigned int *outSize,
                                                           unsigned int *outPadded, unsigned int *outAlign)
{
    unsigned int pad = 0;
    unsigned int align = 0;
    unsigned int base = pad;
    unsigned int size;
    unsigned char flag = (unsigned char)(typeWord.value >> 31);
    if (typeWord.value != 0xe && !(flag & 1))
    {
        size = file->GetTypeSize(typeWord);
        align = file->GetTypeAlignment(typeWord);
    }
    else
    {
        unsigned int elementSize = 0;
        base = 4;
        if (typeWord.value == 0xe)
        {
            elementSize = 2;
            align = 2;
        }
        else if (((unsigned char)(typeWord.value >> 31)) & 1)
        {
            elementSize = file->GetTypeSize(TypeWord(typeWord.value & 0x7fffffff));
            align = file->GetTypeAlignment(TypeWord(typeWord.value & 0x7fffffff));
        }
        size = elementSize * count + base;
        pad = -(int)offset & 3;
    }
    *outSize = size;
    *outPadded = (align - (pad + base + offset) % align) % align + pad;
    *outAlign = align;
    return true;
}

// FUNCTION: 0x004DA9B0
Gff4::Block *Gff4::File::NewBlock(File *ctx, TypeWord typeWord, unsigned int count, void *data)
{
    unsigned int size = 0;
    unsigned int padded = 0;
    unsigned int align = 0;
    GetTypeLayout(ctx, typeWord, count, 0, &size, &padded, &align);

    unsigned int total = size + padded;
    int poolId = 0;
    if (align != 0)
    {
        align = (unsigned int)((int)align >> 1);
        while ((int)align > 0)
        {
            align = (unsigned int)((int)align >> 1);
            ++poolId;
        }
    }

    void *buffer = ECMemory::AllocateSwapped(poolId, total);
    char *blockData = (char *)buffer + padded;
    memset(buffer, 0xff, total);

    Block *block = new Block(this, typeWord, blockData, size, (unsigned int)buffer);
    if (((unsigned char)(typeWord.value >> 31) & 1) || typeWord.value == 0xe)
    {
        *(unsigned int *)blockData = count;
        blockData += 4;
        size -= 4;
    }
    if (data != 0)
    {
        memcpy(blockData, data, size);
    }
    return block;
}

// From src/Resources/0x004DAAA0_Gff4_File_GetRootRef.cpp
// FUNCTION: 0x004DAAA0
Gff4::BlockRef Gff4::RootedFile::GetRootRef()
{
    TemplateView view;
    GetTemplateViewRef(&view, 0);
    return BlockRef(rootBlock, 0, TypeWord(view.GetLabel()));
}

// FUNCTION: 0x004DAAE0
int Gff4::File::FindTemplate(unsigned int label)
{
    return FindTemplateByLabel(label);
}

// FUNCTION: 0x004DAAF0
unsigned int Gff4::File::GetTypeAlignmentFwd(TypeWord typeWord)
{
    return GetTypeAlignment(typeWord);
}

// FUNCTION: 0x004DAB10
unsigned int Gff4::File::GetTypeSizeFwd(TypeWord typeWord)
{
    return GetTypeSize(typeWord);
}

// FUNCTION: 0x004DAB30
bool Gff4::File::FieldLess(const Field &a, const Field &b)
{
    unsigned int alignA = GetTypeAlignment(TypeWord(a.typeWord));
    unsigned int alignB = GetTypeAlignment(TypeWord(b.typeWord));
    if (alignB < alignA)
    {
        return true;
    }
    if (alignA < alignB)
    {
        return false;
    }
    bool less = a.label < b.label;
    return less;
}

// FUNCTION: 0x004DACD0
bool Gff4::Block::IsUnset(unsigned int offset, TypeWord typeWord)
{
    unsigned int length = file->GetTypeSizeFwd(typeWord);
    if (data)
    {
        unsigned char *p = (unsigned char *)data + offset;
        for (unsigned int i = 0; i < length; ++i, ++p)
        {
            if (*p != 0xff)
                return false;
        }
    }
    typedef Map<unsigned int, Block *> Children;
    Children *owner = static_cast<Children *>(children);
    if (owner)
    {
        Children::Iterator i = owner->Begin();
        for (; i.valid; static_cast<Children *>(children)->Next(i))
        {
            unsigned int key = static_cast<Children *>(children)->Key(i);
            if (key >= offset && key < offset + length)
                return false;
        }
    }
    return true;
}

__forceinline bool Gff4::File::FieldOrder::operator()(const Field &a, const Field &b)
{
    return file->FieldLess(a, b);
}

// FUNCTION: 0x004DADD0
bool Gff4::File::WriteBlock(Block *block, unsigned int offset, unsigned char *dest, unsigned int capacity)
{
    unsigned int size = block->size;
    if (offset > capacity)
        return false;
    if (size + offset > capacity)
        return false;
    memmove(dest + offset, block->data, size);
    BlockMap *children = static_cast<BlockMap *>(block->children);
    if (children)
    {
        BlockMap::Iterator cursor = children->Begin();
        if (cursor.valid)
        {
            for (;;)
            {
                Block *child = children->Value(cursor);
                if (child)
                {
                    unsigned int childOffset = ReadOffsetAt(block, children->Key(cursor));
                    if (!WriteBlock(child, childOffset, dest, capacity))
                        return false;
                }
                BlockMap::Tree *tree = &children->entries;
                if (!cursor.valid)
                    break;
                ++cursor.it;
                if (cursor.it == tree->end() || !cursor.valid)
                    break;
            }
        }
    }
    return true;
}

// FUNCTION: 0x004DAF10
bool Gff4::File::AssignBlockOffsets(Block *block, unsigned int *outStart, unsigned int *outEnd)
{
    {
        unsigned int base = *outEnd;
        unsigned int typeWord = block->typeWord;
        unsigned int count = 0;
        if (typeWord == 14 || (static_cast<unsigned char>(typeWord >> 31) & 1))
        {
            count = block->ReadUint32Checked(0, TypeWord(4));
        }

        unsigned int size = 0;
        unsigned int padding = 0;
        unsigned int alignment;
        GetTypeLayout(this, TypeWord(typeWord), count, base, &size, &padding, &alignment);
        *outStart = base + padding;
        *outEnd = *outStart + size;
    }

    BlockMap *children = static_cast<BlockMap *>(block->children);
    if (children)
    {
        BlockMap::Iterator cursor = children->Begin();
        while (cursor.valid)
        {
            unsigned int field = children->Key(cursor);
            Block *child = children->Value(cursor);

            if (child)
            {
                unsigned int childOffset = 0;
                if (!AssignBlockOffsets(child, &childOffset, outEnd))
                {
                    return false;
                }
                block->WriteUint32(field, &childOffset);
            }
            else
            {
                block->WriteUint32(field, &DAT_00AF0F9C);
            }

            if (!cursor.valid)
            {
                break;
            }
            ++cursor.it;
            if (cursor.it == children->entries.end())
            {
                break;
            }
        }
    }
    return true;
}

// FUNCTION: 0x004DB0B0
inline __declspec(noinline) bool Gff4::File::GetTypeLayoutFwd(TypeWord typeWord, unsigned int count,
                                                              unsigned int offset, unsigned int *outSize,
                                                              unsigned int *outPadded, unsigned int *outAlign)
{
    return GetTypeLayout(this, typeWord, count, offset, outSize, outPadded, outAlign);
}

// FUNCTION: 0x004DB0E0
Gff4::Block *Gff4::File::NewBlockFwd(TypeWord typeWord, unsigned int count, void *data)
{
    return NewBlock(this, typeWord, count, data);
}

// FUNCTION: 0x004DB100
bool Gff4::File::IsBlockSizeValid(Block *block)
{
    unsigned int typeWord = block->typeWord;
    unsigned int expectedSize;
    if (typeWord == 14)
    {
        expectedSize = block->ReadUint32Checked(0, TypeWord(4)) * 2 + 4;
        GetTypeAlignmentFwd(TypeWord(typeWord));
    }
    else if (static_cast<unsigned char>(typeWord >> 31) & 1)
    {
        typeWord &= 0x7fffffff;
        unsigned int count = block->ReadUint32Checked(0, TypeWord(4));
        expectedSize = GetTypeSizeFwd(TypeWord(typeWord)) * count + 4;
        GetTypeAlignmentFwd(TypeWord(typeWord));
    }
    else
    {
        expectedSize = GetTypeSizeFwd(TypeWord(typeWord));
        GetTypeAlignmentFwd(TypeWord(typeWord));
    }

    if (expectedSize != block->size)
        return false;

    BlockMap *children = static_cast<BlockMap *>(block->children);
    if (children)
    {
        BlockMap::Iterator cursor = children->Begin();
        if (cursor.valid)
        {
            for (;;)
            {
                Block *child = children->Value(cursor);
                if (child && !IsBlockSizeValid(child))
                    return false;
                BlockMap::Tree *tree = &children->entries;
                if (!cursor.valid)
                    break;
                ++cursor.it;
                if (cursor.it == tree->end() || !cursor.valid)
                    break;
            }
        }
    }
    return true;
}

// From src/Resources/0x004DB240_Gff4_BlockRef_IsFieldUnset.cpp
// FUNCTION: 0x004DB240
bool Gff4::BlockRef::IsFieldUnset(unsigned int id)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field *field = view.FindFieldById(id);
    if (field != 0)
    {
        return block->IsUnset(AddOffset(static_cast<volatile unsigned int &>(blockOffset),
                                        GetFieldOffset(static_cast<volatile Gff4::Field *>(field))),
                              TypeWord(field->typeWord));
    }
    return true;
}

static __forceinline Gff4::TypeWord SelectListCountType(Gff4::Block *&selected, Gff4::Block *child)
{
    selected = child;
    return Gff4::TypeWord(4);
}

// FUNCTION: 0x004DB2A0
unsigned int Gff4::BlockRef::GetListCount()
{
    Block *child = 0;
    if (block->FindChild(blockOffset, &child))
    {
        Block *selected = child;
        return selected->ReadUint32Checked(0, SelectListCountType(selected, child));
    }
    return 0;
}

// FUNCTION: 0x004DB2E0
void *Gff4::BlockRef::GetStructListElement(void *out, unsigned int index)
{
    Block *volatile child = 0;
    if (block->FindChild(blockOffset, (Block **)&child))
    {
        int size = block->file->GetTypeSizeFwd(TypeWord(offset));
        SetStructListRef(static_cast<BlockRef *>(out), child, size * index + 4, offset & 0xbfffffff);
        return out;
    }
    Gff4::BlockRef *o = (Gff4::BlockRef *)out;
    o->block = 0;
    o->blockOffset = 0;
    o->offset = 0;
    return out;
}

// FUNCTION: 0x004DB360
unsigned int *Gff4::BlockRef::ReadDword(unsigned int *out)
{
    unsigned int v = block->ReadUint32Checked(blockOffset, TypeWord(4));
    *out = v;
    return out;
}

// From src/Resources/0x004DB5B0_Gff4_File_IsRootBlockValid.cpp
// FUNCTION: 0x004DB5B0
bool Gff4::RootedFile::IsRootBlockValid()
{
    return IsBlockSizeValid(rootBlock);
}

// FUNCTION: 0x004DB9D0 Map<unsigned int,Gff4::Block *>::Insert
// FUNCTION: 0x004DBA00 ECBase::ECDynArray<Gff4::Field>::operator=
// FUNCTION: 0x004DBA20 ECBase::ECDynArray<Gff4::Template>::IndexOf
// FUNCTION: 0x004DBDE0 ECBase::ECDynArray<Gff4::Field>::ECDynArray

// FUNCTION: 0x004DBF40
bool RootedFile::Write(ECBase::ECDynArray<unsigned char> &output)
{
    unsigned int headerSize = ComputeHeaderSize();
    unsigned int start;
    unsigned int end = 0;
    AssignBlockOffsets(rootBlock, &start, &end);
    output.resize(end + headerSize, 0xff);
    WriteHeader(output.Begin());
    WriteBlock(rootBlock, 0, output.Begin() + headerSize, end);
    return true;
}

// From src/Resources/0x004DC150_Gff4_Template_AddField_int_int_int.cpp
// FUNCTION: 0x004DC000 Map<unsigned int,Gff4::Block *>::Map<unsigned int,Gff4::Block *>

// FUNCTION: 0x004DC150
void Gff4::Template::AddField(unsigned int id, FieldType type, int offset)
{
    Field bd = Field();
    bd.label = id;
    bd.typeWord = type.value;
    bd.offset = offset;
    fields.push_back(bd);
    fieldCount = fields.size();
}

// Takes the child block stored at offset out of this block (zero if none) and clears the offset word.
// FUNCTION: 0x004DC210
bool Gff4::Block::RemoveChild(unsigned int offset, Block **child)
{
    typedef Map<unsigned int, Block *> ChildMap;
    *child = 0;
    if (children)
    {
        ChildMap::Iterator result = static_cast<ChildMap *>(children)->TryFind(offset);
        if (result.valid)
        {
            *child = result.it->second;
            static_cast<ChildMap *>(children)->entries.erase(result.it);
        }
        if (static_cast<ChildMap *>(children)->entries.size() == 0)
        {
            delete static_cast<ChildMap *>(children);
            children = 0;
        }
    }
    WriteUint32(offset, &DAT_00AF0F9C);
    return true;
}

// FUNCTION: 0x004DC430
void Gff4::Block::Clear()
{
    typedef Map<unsigned int, Block *> Children;
    if (children)
    {
        Children::Iterator i = static_cast<Children *>(children)->Begin();
        if (i.valid)
        {
            for (;;)
            {
                bool cur = i.valid;
                Block *child = static_cast<Children *>(children)->Value(i);
                if (child)
                {
                    child->Clear();
                    delete child;
                }
                Children::Tree *t = &static_cast<Children *>(children)->entries;
                if (!cur)
                    break;
                ++i.it;
                if (i.it == t->end() || !i.valid)
                    break;
            }
        }
        delete static_cast<Children *>(children);
        children = 0;
    }
    ::operator delete(buffer);
    buffer = 0;
    data = 0;
}

// FUNCTION: 0x004DC530
bool Gff4::Block::SetChild(unsigned int offset, void *value)
{
    typedef Map<unsigned int, Block *> ChildMap;
    Block *child = static_cast<Block *>(value);
    if (child && !children)
        children = new ChildMap(0);

    ChildMap *map = static_cast<ChildMap *>(children);
    if (map)
    {
        ChildMap::Iterator found = map->TryFind(offset);
        if (found.valid)
        {
            Block *previous = found.it->second;
            if (previous)
            {
                // VC8 merges these calls. Keeping replacement and removal separate here
                // gives the original registers for the child and the map iterator.
                if (child)
                    previous->Clear();
                else
                    previous->Clear();
                delete previous;
            }

            if (child)
            {
                static_cast<ChildMap *>(children)->ValueOrDefault(found) = child;
                goto writeOffset;
            }
            static_cast<ChildMap *>(children)->entries.erase(found.it);
            if (static_cast<ChildMap *>(children)->entries.empty())
            {
                delete static_cast<ChildMap *>(children);
                children = 0;
            }
        }
        else
        {
            if (child)
                static_cast<ChildMap *>(children)->entries.insert(ChildMap::Tree::value_type(offset, child));
            goto writeOffset;
        }
    }
    _ReadWriteBarrier();
writeOffset:
    WriteUint32(offset, &DAT_00AF0F9C);
    return true;
}

// FUNCTION: 0x004DC680
bool Gff4::Block::RemoveChild(unsigned int offset)
{
    typedef Map<unsigned int, Block *> ChildMap;
    if (this->children != 0)
    {
        ChildMap::Tree::iterator it;
        bool found = false;
        {
            ChildMap::Iterator result = static_cast<ChildMap *>(this->children)->TryFind(offset);
            if (result.valid)
            {
                it = result.it;
                found = true;
            }
        }
        if (found)
        {
            Block *child = it->second;
            if (child != 0)
            {
                child->Clear();
                delete child;
            }
            static_cast<ChildMap *>(this->children)->entries.erase(it);
        }
        if (static_cast<ChildMap *>(this->children)->entries.size() == 0)
        {
            delete static_cast<ChildMap *>(this->children);
            this->children = 0;
        }
    }
    WriteUint32(offset, &DAT_00AF0F9C);
    return true;
}

template <class I> static __forceinline void AssignBlockMapIterator(I &dst, const I &src)
{
    dst.it = src.it;
    dst.valid = src.valid;
}

// FUNCTION: 0x004DC750
bool Gff4::Block::ResizeData(unsigned int newSize, unsigned int prefix, unsigned int alignment)
{
    char *oldData = static_cast<char *>(data);
    unsigned int oldSize = size;
    char *oldBuffer = static_cast<char *>(buffer);
    if (oldSize != newSize || oldData - oldBuffer != prefix ||
        reinterpret_cast<unsigned int>(oldBuffer) % alignment != 0)
    {
        int pool;
        if (alignment)
        {
            int bits = 0;
            int remaining = alignment;
            while ((remaining >>= 1) > 0)
                ++bits;
            pool = bits;
        }
        else
        {
            pool = 0;
        }

        char *allocation = static_cast<char *>(ECMemory::AllocateSwapped(pool, newSize + prefix));
        char *payload = allocation + prefix;
        memset(allocation, 0xff, newSize + prefix);
        memmove(payload, oldData, oldSize < newSize ? oldSize : newSize);
        data = payload;
        size = newSize;
        buffer = allocation;
        ::operator delete(oldBuffer);

        if (oldSize > newSize && children)
        {
            BlockChildMap::Iterator i = static_cast<BlockChildMap *>(children)->Begin();
            while (i.valid)
            {
                if (static_cast<BlockChildMap *>(children)->Key(i) >= newSize)
                {
                    Block *child = static_cast<BlockChildMap *>(children)->Value(i);
                    if (child)
                    {
                        child->Clear();
                        delete child;
                    }
                    BlockChildMap *map = static_cast<BlockChildMap *>(children);
                    AssignBlockMapIterator(i, map->Erase(i));
                }
                else
                {
                    static_cast<BlockChildMap *>(children)->Next(i);
                }
            }
            if (static_cast<Map<unsigned int, Block *> *>(children)->entries.size() == 0)
            {
                delete static_cast<Map<unsigned int, Block *> *>(children);
                children = 0;
            }
        }
    }
    return true;
}

static __forceinline bool CheckShiftBounds(unsigned int pos, int delta, unsigned int size, unsigned int &end)
{
    if (pos < size)
    {
        end = pos + delta;
        if (static_cast<int>(end) >= 0 && end < size)
            return true;
    }
    return false;
}

// NONMATCHING: 314 bytes differ; exact size 567 bytes; bounds failure return sits at +0x47 (exe +0x34), end/newKey slots 0x1c/0x20 swap, and loop keeps 0 in ebp / _Mycont in edi (exe _Mycont ebp, kept edi)
// FUNCTION: 0x004DC930
bool Gff4::Block::ShiftData(unsigned int pos, int delta)
{
    unsigned int end;
    if (!CheckShiftBounds(pos, delta, size, end))
        return false;
    char *src = static_cast<char *>(data) + pos;
    char *dst = src + delta;
    unsigned int count = abs(delta);
    unsigned int moved;
    if (dst > src)
    {
        moved = size - pos - count;
        memmove(dst, src, moved);
        memset(src, 0xff, count);
    }
    else
    {
        moved = size - pos;
        memmove(dst, src, moved);
        memset(dst + moved, 0xff, count);
    }
    if (children)
    {
        Map<unsigned int, Block *> *kept = new Map<unsigned int, Block *>(0);
        BlockChildMap::Iterator i;
        static_cast<BlockChildMap *>(children)->BeginInto(i);
        while (i.valid)
        {
            unsigned int key = static_cast<BlockChildMap *>(children)->Key(i);
            unsigned int newKey = key;
            bool keep = false;
            if (key < pos)
            {
                if (key < end)
                    keep = true;
            }
            else if (key < pos + moved)
            {
                newKey = key + delta;
                keep = true;
            }
            if (keep)
            {
                kept->Insert(newKey, static_cast<BlockChildMap *>(children)->ValueOrDefault(i));
            }
            else
            {
                Block *child = static_cast<BlockChildMap *>(children)->ValueOrDefault(i);
                if (child)
                {
                    child->Clear();
                    delete child;
                }
            }
            static_cast<BlockChildMap *>(children)->Next(i);
        }
        delete static_cast<Map<unsigned int, Block *> *>(children);
        children = kept;
        if (kept->entries.empty())
        {
            delete kept;
            children = 0;
        }
    }
    return true;
}

enum TypeFlagBit
{
    ReferenceBit = 29,
    StructBit = 30,
    ListBit = 31
};

static __forceinline unsigned char TypeFlag(unsigned int word, TypeFlagBit bit)
{
    return static_cast<unsigned char>(word >> bit) & 1;
}

static __forceinline unsigned TypeIndex(const Gff4::TypeWord &type)
{
    return type.value & 0xffff;
}

// FUNCTION: 0x004DCB70
bool Gff4::File::ConvertToType(Block *block, File *sourceFile, TypeWord target, File *targetFile, Block **out)
{
    *out = 0;
    if (!block)
        return true;
    TypeWord source(block->typeWord);
    bool reference = TypeFlag(source, ReferenceBit);
    if ((!reference || TypeIndex(source) != 0xffff) && !TypeFlag(source, StructBit) && source.value == target.value)
    {
        *out = block;
        return true;
    }
    unsigned char compatible = 0;
    compatible |= (reference && TypeIndex(source) == 0xffff && TypeFlag(source, ListBit) &&
                   TypeFlag(target, ReferenceBit) && TypeIndex(target) == 0xffff && TypeFlag(target, ListBit))
                      ? 1
                      : 0;
    compatible |=
        (TypeFlag(source, StructBit) && TypeFlag(target, StructBit) && reference == TypeFlag(target, ReferenceBit) &&
         TypeFlag(source, ListBit) == TypeFlag(target, ListBit) &&
         StructTypesMatch(sourceFile, source, targetFile, target))
            ? 1
            : 0;
    if (compatible)
    {
        unsigned int count = 0;
        bool isList = TypeFlag(source, ListBit);
        if (isList)
            count = block->ReadUint32Checked(0, TypeWord(4));
        // VC8 reloads the stored count for the layout calculation.
        _ReadWriteBarrier();
        unsigned int size = 0, padded = 0, align = 0;
        GetTypeLayout(targetFile, target, count, 0, &size, &padded, &align);
        unsigned int total = size + padded;
        int pool = 0;
        if (align != 0)
        {
            align = (unsigned int)((int)align >> 1);
            while ((int)align > 0)
            {
                align = (unsigned int)((int)align >> 1);
                ++pool;
            }
        }
        void *buffer = ECMemory::AllocateSwapped(pool, total);
        char *data = static_cast<char *>(buffer) + padded;
        memset(buffer, 0xff, total);
        Block *converted = new Block(this, target, data, size, reinterpret_cast<unsigned int>(buffer));
        if (isList)
        {
            converted->WriteUint32(0, &count);
            const TypeWord targetElement = ElementType(target);
            unsigned int sourceSize = sourceFile->GetTypeSize(ElementType(source));
            unsigned int targetSize = targetFile->GetTypeSize(ElementType(target));
            for (unsigned int i = 0; i < count; ++i)
            {
                const unsigned int sourceOffset = 4 + i * sourceSize;
                if (!ConvertValue(sourceFile, block, sourceOffset, ElementType(source), targetFile, converted,
                                  4 + i * targetSize, targetElement))
                {
                    if (converted)
                    {
                        converted->Clear();
                        delete converted;
                    }
                    if (block)
                    {
                        block->Clear();
                        delete block;
                    }
                    return false;
                }
            }
            if (block)
            {
                block->Clear();
                delete block;
            }
            *out = converted;
            return true;
        }
        if (!ConvertValue(sourceFile, block, 0, source, targetFile, converted, 0, target))
        {
            if (converted)
            {
                converted->Clear();
                delete converted;
            }
            if (block)
            {
                block->Clear();
                delete block;
            }
            return false;
        }
        if (block)
        {
            block->Clear();
            delete block;
        }
        *out = converted;
        return true;
    }
    if (block)
    {
        block->Clear();
        delete block;
    }
    *out = 0;
    return true;
}

static __forceinline unsigned char IsReferenceValue(unsigned word)
{
    return (unsigned char)(word >> 29) & 1;
}

static __forceinline unsigned char IsGenericValue(unsigned word)
{
    if (IsReferenceValue(word) && (word & 0xffff) == 0xffff)
        return 1;
    return 0;
}

static __forceinline const Gff4::Field *FindCorrespondingField(Gff4::TemplateView &view, const Gff4::Field &field)
{
    unsigned id = field.label;
    return view.FindFieldById(id);
}

static __forceinline unsigned AddFieldOffset(unsigned base, unsigned offset)
{
    unsigned result = base + offset;
    return result;
}

// Moves the child block stored at `input` in src over to `out`, converting it to `target`;
// a generic reference also records the converted block's type word at dstOffset.
static __forceinline bool AdoptChild(Gff4::File *self, Gff4::File *srcFile, Gff4::Block *src, unsigned input,
                                     bool valid, unsigned target, Gff4::File *dstFile, Gff4::Block *out,
                                     unsigned childOffset, unsigned dstOffset, const Gff4::TypeWord &dstType,
                                     unsigned char dstList)
{
    using namespace Gff4;
    Block *child = 0;
    Block *converted = 0;
    Block *result = 0;
    if (src->RemoveChild(input, &child))
    {
        if (valid)
        {
            Block *taken = child;
            if (self->ConvertToType(taken, srcFile, TypeWord(target), dstFile, &converted))
            {
                result = converted;
                out->SetChild(childOffset, result);
            }
            else
            {
                if (taken)
                {
                    taken->Clear();
                    delete taken;
                }
                return false;
            }
        }
        else
        {
            Block *discarded = child;
            if (discarded)
            {
                discarded->Clear();
                delete discarded;
            }
        }
    }
    if ((unsigned char)dstType.IsGenericReference() && !dstList && result)
    {
        unsigned actualType = result->typeWord;
        out->WriteUint32(dstOffset, &actualType);
        return true;
    }
    return true;
}

// FUNCTION: 0x004DCF00
bool Gff4::File::ConvertValue(File *srcFile, Block *src, unsigned srcOffset, TypeWord srcType, File *dstFile,
                              Block *dst, unsigned dstOffset, TypeWord dstType)
{
    TemplateView srcView;
    TemplateView dstView;
    unsigned char srcList = (srcType.value >> 31) & 1;
    if (!srcList && !IsGenericValue(srcType.value) && !IsReferenceValue(srcType.value))
    {
        unsigned dstWord = dstType.value;
        if ((unsigned char)(srcType.value >> 30) & 1)
        {
            if (((unsigned char)(dstWord >> 30) & 1) && !((unsigned char)(dstWord >> 31) & 1) &&
                !((unsigned char)(dstWord >> 29) & 1) && StructTypesMatch(srcFile, srcType, dstFile, dstType))
            {
                srcFile->GetTemplateView(&srcView, srcType.value & 0xffff);
                dstFile->GetTemplateView(&dstView, dstWord & 0xffff);
                unsigned count = srcView.GetFieldCount();
                unsigned i = 0;
                if (i < count)
                {
                    do
                    {
                        const Field &from = *static_cast<const Field *>(srcView.GetFieldByIndex(i));
                        const Field *__restrict to = FindCorrespondingField(dstView, from);
                        if (to)
                        {
                            unsigned fromType = from.typeWord, toType = to->typeWord;
                            unsigned fromOffset = from.offset, toOffset = to->offset;
                            _ReadBarrier();
                            const unsigned fromAbsolute = AddFieldOffset(srcOffset, fromOffset);
                            const unsigned toAbsolute = AddFieldOffset(dstOffset, toOffset);
                            if (!ConvertValue(srcFile, src, fromAbsolute, TypeWord(fromType), dstFile, dst, toAbsolute,
                                              TypeWord(toType)))
                                return false;
                        }
                    } while (++i < count);
                    return true;
                }
            }
        }
        else if ((srcType.value & 0xffff) == (dstWord & 0xffff) && dstWord == (dstWord & 0xffff))
        {
            unsigned size = srcFile->GetTypeSize(srcType);
            memcpy(static_cast<char *>(dst->data) + dstOffset, static_cast<const char *>(src->data) + srcOffset, size);
            {
                Block *scalarChild = 0;
                if (srcType.value == 14)
                {
                    if (src->RemoveChild(srcOffset, &scalarChild) && scalarChild)
                        dst->SetChild(dstOffset, scalarChild);
                }
                else if (srcType.value == 17)
                {
                    if (src->RemoveChild(srcOffset + 4, &scalarChild) && scalarChild)
                    {
                        dst->SetChild(dstOffset + 4, scalarChild);
                        return true;
                    }
                }
            }
        }
    }
    else
    {
        unsigned dstWord = dstType.value;
        unsigned char dstList = (unsigned char)(dstWord >> 31) & 1;
        if (srcList == dstList)
        {
            unsigned char srcReference = (srcType.value >> 29) & 1;
            int srcGeneric = srcReference && (srcType.value & 0xffff) == 0xffff;
            unsigned char dstReference = (unsigned char)(dstWord >> 29) & 1;
            int dstGeneric = dstReference && (dstWord & 0xffff) == 0xffff;
            if ((unsigned char)srcGeneric == (unsigned char)dstGeneric && srcReference == dstReference &&
                (!((unsigned char)(srcType.value >> 30) & 1) || StructTypesMatch(srcFile, srcType, dstFile, dstType)))
            {
                bool valid = true;
                unsigned translated = dstWord;
                unsigned childOffset = dstOffset;
                unsigned target = dstWord, input = srcOffset;
                if (!srcList)
                {
                    if ((unsigned char)srcType.IsGenericReference())
                    {
                        unsigned actualType = src->ReadUint32Checked(input, srcType);
                        if ((unsigned char)(actualType >> 30) & 1)
                        {
                            valid = TranslateStructType(srcFile, actualType, dstFile, &translated);
                            target = translated;
                        }
                        else
                        {
                            target = actualType;
                        }
                        input += 4;
                        childOffset = dstOffset + 4;
                    }
                    else
                    {
                        if (!srcReference)
                            return false;
                        target &= 0xdfffffff;
                    }
                }

                return AdoptChild(this, srcFile, src, input, valid, target, dstFile, dst, childOffset, dstOffset,
                                  dstType, dstList);
            }
        }
    }
    _ReadWriteBarrier();
    return true;
}

// FUNCTION: 0x004DD320
bool Gff4::File::ReadBlockFromImage(const void *source, unsigned int limit, unsigned int offset,
                                    Gff4::TypeWord typeWord, Gff4::Block **out)
{
    const unsigned char *image = static_cast<const unsigned char *>(source);
    const TypeWord tw = typeWord;
    unsigned int pos = offset;
    if (pos <= limit)
    {
        unsigned int count = 0;
        Gff4::Block *block = 0;
        if (tw.value == 0xe || (((unsigned char)(tw.value >> 31)) & 1))
        {
            memcpy(&count, image + pos, sizeof(count));
        }
        unsigned int copySize, total, padding, align;
        {
            unsigned int size = 0;
            unsigned int pad = 0;
            align = 0;
            GetTypeLayout(this, tw, count, 0, &size, &pad, &align);

            copySize = size;
            padding = pad;
            total = padding + copySize;
        }
        if (copySize + pos <= limit)
        {
            int poolId;
            if (align != 0)
            {
                int bits = 0;
                int a = align;
                while ((a = a >> 1) > 0)
                {
                    ++bits;
                }
                poolId = bits;
            }
            else
            {
                poolId = 0;
            }
            void *base = ECMemory::AllocateSwapped(poolId, total);
            unsigned char *data = static_cast<unsigned char *>(base) + padding;
            memset(base, 0xff, total);
            memcpy(data, image + pos, copySize);
            block = new Block(this, tw, data, copySize, reinterpret_cast<unsigned int>(base));
            if (static_cast<unsigned char>(tw.value >> 31) & 1)
            {
                unsigned elemType = tw.value & 0x7fffffff;
                unsigned stride = GetTypeSizeFwd(elemType);
                unsigned int i = 0;
                if (i < count)
                {
                    unsigned int cur = 4;
                    do
                    {
                        if (!ReadValueFromImage(image, limit, block, cur, elemType))
                        {
                            if (block)
                            {
                                block->Clear();
                                delete block;
                            }
                            return false;
                        }
                        cur += stride;
                    } while (++i < count);
                }
            }
            else if ((((unsigned char)(tw.value >> 30)) & 1) && !ReadValueFromImage(image, limit, block, 0, tw))
            {
                if (block)
                {
                    block->Clear();
                    delete block;
                }
                return false;
            }
            *out = block;
            return true;
        }
    }
    return false;
}

// Defined before ReadValueFromImage so VC8 C2 visits the mutually recursive
// ReadBlockFromImage <-> ReadValueFromImage SCC in the original order (matching
// 0x004DD520 to 0 bytes). Call-graph post-order still emits RootedFile::Load
// after RootedFile::Reset (0x004DF3E0).
// From src/Resources/0x004DF3E0_Gff4_RootedFile_Load.cpp
// FUNCTION: 0x004DF3E0
bool Gff4::RootedFile::Load(const void *volatile image, unsigned int size)
{
    const void *data = image;
    unsigned int viewStorage[2];
    ImageView &view = *(ImageView *)viewStorage;
    view.data = const_cast<void *>(data);
    view.size = size;
    if (!IsGff4(view))
    {
        return false;
    }
    else
    {
        Reset();
        bool ok = ReadTemplates(data, size);
        Block *out = 0;
        if (ok)
        {
            unsigned int hdr = ((const unsigned int *)view.data)[6];
            TemplateView tv;
            view.GetTemplateView(&tv, 0);
            unsigned int label = (unsigned int)tv.GetLabel();
            ok = ReadBlockFromImage((const char *)data + hdr, size - hdr, 0, TypeWord(label | 0x40000000), &out);
            if (ok)
            {
                rootBlock = out;
            }
        }
        return ok;
    }
    return false;
}

namespace Gff4
{
static __forceinline int IsGenericRefWord(const TypeWord &type)
{
    bool flag = ((type.value >> 29) & 1) != 0;
    if (flag)
    {
        unsigned int lo = type.value & 0xffff;
        if (lo == 0xffff)
            return 1;
    }
    return 0;
}

static __forceinline unsigned char IsRefWord(const TypeWord &type)
{
    return (unsigned char)((type.value >> 31) & 1);
}

static __forceinline unsigned char IsListWord(const TypeWord &type)
{
    return (unsigned char)((type.value >> 29) & 1);
}

static __forceinline TypeWord ReadFieldTypeWord(const Field *field)
{
    return TypeWord(field->typeWord);
}

static __forceinline unsigned ReadFieldOffset(const Field *field, unsigned base)
{
    return base + field->offset;
}

static __forceinline File *ResetChildOut(File *self, Block *&out)
{
    out = 0;
    return self;
}

static __forceinline bool ReadChildBlock(File *self, const void *image, const unsigned &size, unsigned offset,
                                         TypeWord type, Block *block, unsigned fieldOffset)
{
    Block *child;
    return ResetChildOut(self, child)->ReadBlockFromImage(image, size, offset, type, &child) &&
           block->SetChild(fieldOffset, child);
}

} // namespace Gff4

// FUNCTION: 0x004DD520
bool Gff4::File::ReadValueFromImage(const void *image, unsigned size, Block *block, unsigned base, TypeWord typeWord)
{
    if (IsRefWord(typeWord) || IsGenericRefWord(typeWord) || IsListWord(typeWord) || typeWord.value == 0xe)
    {
        unsigned offset = base;
        TypeWord type = typeWord;
        if (!IsRefWord(typeWord))
        {
            if (IsGenericRefWord(typeWord))
            {
                type = block->ReadUint32Checked(offset, typeWord);
                offset += 4;
            }
            else if (IsListWord(typeWord))
            {
                type = typeWord.value & 0xdfffffff;
            }
            else if (typeWord.value != 0xe)
            {
                return false;
            }
        }
        unsigned imageOffset = block->ReadUint32Checked(offset, 4);
        if (imageOffset != 0xffffffff)
        {
            if (!ReadChildBlock(this, image, size, imageOffset, type, block, offset))
                return false;
        }
    }
    else if (typeWord.value == 0x11)
    {
        unsigned offset = base + 4;
        unsigned imageOffset = block->ReadUint32Checked(offset, 0x11);
        if (imageOffset != 0 && imageOffset != 0xffffffff)
        {
            if (!ReadChildBlock(this, image, size, imageOffset, 0xe, block, offset))
                return false;
        }
    }
    else if ((unsigned char)((typeWord.value >> 30) & 1) != 0)
    {
        TemplateView view;
        GetTemplateViewRef(&view, typeWord.value & 0xffff);
        unsigned count = (unsigned)view.GetFieldCount();
        unsigned fieldBase = base;
        for (unsigned i = 0; i < count; ++i)
        {
            Field *field = static_cast<Field *>(view.GetFieldByIndex((int)i));
            if (!ReadValueFromImage(image, size, block, ReadFieldOffset(field, fieldBase), ReadFieldTypeWord(field)))
                return false;
        }
        return true;
    }
    return true;
}

// FUNCTION: 0x004DD730
void Gff4::BlockRef::ResizeList(unsigned int count)
{
    unsigned int listCount = GetListCount();
    unsigned int n = count;
    if (n == 0)
    {
        block->RemoveChild(blockOffset);
        return;
    }
    if (n != listCount)
    {
        Gff4::Block *child = 0;
        if (block->FindChild(blockOffset, &child))
        {
            TypeWord type(offset | 0x80000000);
            unsigned int outSize, outPadded, outAlign;
            PrepareListLayout(block, outSize, outPadded, outAlign)
                ->GetTypeLayoutFwd(type, n, 0, &outSize, &outPadded, &outAlign);
            Gff4::Block *target = *(Block *volatile *)&child;
            target->WriteUint32(0, &count);
            target->ResizeData(outSize, outPadded, outAlign);
        }
        else
        {
            TypeWord type(offset | 0x80000000);
            Block *created = block->file->NewBlockFwd(type, n, 0);
            block->SetChild(blockOffset, created);
        }
    }
}

// FUNCTION: 0x004DD810
bool Gff4::BlockRef::RemoveListElement(unsigned int index)
{
    Block *child = 0;
    if (block->FindChild(blockOffset, &child))
    {
        unsigned int count = child->ReadUint32Checked(0, TypeWord(4));
        if (index < count)
        {
            unsigned int elemSize = child->file->GetTypeSizeFwd(ElementType(offset));
            unsigned int pos = elemSize * index;
            unsigned int newCount = count - 1;
            pos += 4;
            if (index != newCount && !child->ShiftData(pos + elemSize, static_cast<int>(0u - elemSize)))
                return false;
            TypeWord type(offset | 0x80000000u);
            unsigned int outSize = 0, outPadded = 0, outAlign = 0;
            block->file->GetTypeLayoutFwd(type, newCount, 0, &outSize, &outPadded, &outAlign);
            child->WriteUint32(0, &newCount);
            return child->ResizeData(outSize, outPadded, outAlign);
        }
    }
    return false;
}

// From src/Resources/0x004DD910_Gff4_BlockRef_AppendStructListElement.cpp
// FUNCTION: 0x004DD910
void *Gff4::BlockRef::AppendStructListElement(void *outRef)
{
    unsigned int n = GetListCount();
    n = n + 1;
    ResizeList(n);
    GetStructListElement(outRef, n);
    return outRef;
}

// From src/Resources/0x004DD940_Gff4_BlockRef_NewStructBlock.cpp
// FUNCTION: 0x004DD940
void Gff4::BlockRef::NewStructBlock(unsigned int structType)
{
    unsigned int typeWord = structType | 0x40000000;
    void *pvVar1 = block->file->NewBlockFwd(TypeWord(typeWord), 0, 0);
    block->SetChild(blockOffset + 4, pvVar1);
    structType = typeWord;
    block->WriteUint32(blockOffset, &structType);
}

// FUNCTION: 0x004DDC70 Gff4::File::~File

// FUNCTION: 0x004DDE40
Gff4::Template Gff4::File::BuildTemplate(Template value)
{
    std::sort(value.fields.begin(), value.fields.end(), FieldOrder(this));

    unsigned int total = 0;
    unsigned int i = 0;
    if (value.fieldCount > 0)
    {
        do
        {
            Field &field = value.fields[i];
            unsigned int alignment = GetTypeAlignment(*(TypeWord *)&field.typeWord);
            total += (alignment - total % alignment) % alignment;
            field.offset = total;
            total += GetTypeSize(*(TypeWord *)&field.typeWord);
            ++i;
        } while (i < value.fieldCount);
    }

    if (value.fieldCount)
    {
        Field &firstField = value.fields[0];
        unsigned int alignment = GetTypeAlignment(*(TypeWord *)&firstField.typeWord);
        total += (alignment - total % alignment) % alignment;
    }

    Field *data = const_cast<Field *>(value.fields.GetData());
    TemplateView view;
    view.imageBase = 0;
    view.imageSize = 0;
    view.record = (TemplateRecord *)&value;
    view.fields = data;

    Template result;
    ECBase::ECDynArray<Field> &fields = result.fields;
    result.templateId = view.GetLabel();
    result.structSize = total;
    for (unsigned int j = 0; j < (unsigned int)view.GetFieldCount(); ++j)
    {
        Field *source = (Field *)view.GetFieldByIndex(j);
        Field field;
        InitializeField(field, source->label, source->typeWord, source->offset);
        fields.push_back(field);
        result.fieldCount = result.fields.size();
    }
    return result;
}

// FUNCTION: 0x004DE0D0
bool Gff4::File::ExpandStructTemplates(unsigned int templateIndex)
{
    unsigned int count = templates.size();
    unsigned int i = 0;
    if (i < count)
        do
        {
            TemplateView view = MakeTemplateView(templates[i]);
            unsigned int fieldCount = view.GetFieldCount();
            for (unsigned int j = 0; j < fieldCount; ++j)
            {
                Field *binding = static_cast<Field *>(view.GetFieldByIndex(j));
                if (static_cast<unsigned short>(binding->typeWord) == templateIndex &&
                    (static_cast<unsigned char>(binding->typeWord >> 30) & 1) &&
                    !(static_cast<unsigned char>(binding->typeWord >> 29) & 1) &&
                    !(static_cast<unsigned char>(binding->typeWord >> 31) & 1))
                {
                    unsigned int label = view.GetLabel();
                    Template local(label);
                    unsigned int k = 0;
                    do
                    {
                        Field *field = static_cast<Field *>(view.GetFieldByIndex(k));
                        local.AddField(field->label, reinterpret_cast<const FieldType &>(field->typeWord));
                        ++k;
                    } while (k < fieldCount);
                    templates[i] = MakeSortedStruct(BuildTemplate(local));
                    ExpandStructTemplates(i);
                    break;
                }
            }
            ++i;
        } while (i < count);
    return true;
}

// FUNCTION: 0x004DE340
template <> ECBase::ECDynArray<Gff4::Template>::ECDynArray(const ECDynArray &other)
{
    ECBase::ECDynArrayCopyAssign(*this, other);
}

// FUNCTION: 0x004DE3A0
template <> ECBase::ECDynArray<Gff4::Template> &ECBase::ECDynArray<Gff4::Template>::operator=(const ECDynArray &other)
{
    ECBase::ECDynArrayCopyAssign(*this, other);
    return *this;
}

// FUNCTION: 0x004DE3C0
template <> void std::vector<Gff4::Template>::reserve(size_type _Count)
{
    if (max_size() < _Count)
        _Xlen();
    else if (capacity() < _Count)
    {
        pointer _Ptr = this->_Alval.allocate(_Count);

        _TRY_BEGIN
        _Umove(begin(), end(), _Ptr);
        _CATCH_ALL
        this->_Alval.deallocate(_Ptr, _Count);
        _RERAISE;
        _CATCH_END

        size_type _Size = size();
        if (_Myfirst != 0)
        {
            _Destroy(_Myfirst, _Mylast);
            this->_Alval.deallocate(_Myfirst, _Myend - _Myfirst);
        }

        _Myend = _Ptr + _Count;
        _Mylast = _Ptr + _Size;
        _Myfirst = _Ptr;
    }
}

// FUNCTION: 0x004DE780
int Gff4::File::SetRootTemplate(void *templateByValue)
{
    templates[0] = MakeSortedStruct(*(const Template *)templateByValue);
    ExpandStructTemplates(0);
    return 0;
}

// The template-array reserve wrapper calls VC8 reserve only above the current count.
// FUNCTION: 0x004DE870
template <> inline __declspec(noinline) void ECBase::ECDynArray<Gff4::Template>::ReserveIfAboveSize(unsigned int count)
{
    if (count > size())
        reserve(count);
}

// FUNCTION: 0x004DEA20
int Gff4::File::DefineRootTemplate(void *templateByValue)
{
    return SetRootTemplate(
        const_cast<Template *>(&static_cast<const Template &>(BuildTemplate(*(const Template *)templateByValue))));
}

// From src/Resources/RootedFile.cpp
// FUNCTION: 0x004DEAC0
int Gff4::RootedFile::DefineRootTemplate(void *templateByValue)
{
    if (pendingTemplates == 0)
    {
        pendingTemplates = new File(*this);
    }
    return pendingTemplates->DefineRootTemplate(templateByValue);
}

// From src/Resources/0x004DEB60_Gff4_RootedFile_CommitRootBlock.cpp
// FUNCTION: 0x004DEB60
bool Gff4::RootedFile::CommitRootBlock()
{
    File *pending = pendingTemplates;
    if (pending != 0)
    {
        if (rootBlock != 0)
        {
            Block *out;
            bool ok = ConvertToType(TakeRoot(&out), this, 0x40000000, pending, &out);
            rootBlock = out;
            pending = pendingTemplates;
            head = pending->head;
            templates = pending->templates;
            File *p = pendingTemplates;
            if (p != 0)
            {
                p->templates.~ECDynArray();
                ::operator delete(p);
            }
            pendingTemplates = 0;
            return ok;
        }
        head = pending->head;
        templates = pending->templates;
        File *p = pendingTemplates;
        if (p != 0)
        {
            p->templates.~ECDynArray();
            ::operator delete(p);
        }
        pendingTemplates = 0;
        rootBlock = NewBlock(this, 0x40000000, 0, 0);
        return true;
    }
    return false;
}

// FUNCTION: 0x004DEC40 std::vector<Gff4::Template>::push_back
// FUNCTION: 0x004DECD0 ECBase::ECDynArray<Gff4::Template>::ECDynArray
// FUNCTION: 0x004DED50
template <> void ECBase::ECDynArray<Gff4::Template>::Clear(bool release)
{
    if (release)
    {
        clear();
        std::vector<Gff4::Template>().swap(*this);
    }
    else if (InlineSize() != 0)
    {
        resize(0);
    }
}

// FUNCTION: 0x004DEE40
Gff4::File::File() : head(), templates(0)
{
    head.magic = 0x20464647;
    head.version = 0x302e3456;
    head.platform = 0x20204350;
    Gff4::Template value;
    value.structSize = -1;
    templates.push_back(value);
}

// FUNCTION: 0x004DEF00
void Gff4::File::Reset()
{
    head.structCount = 0;
    head.dataOffset = 0;
    templates.Clear(false);
}

// FUNCTION: 0x004DEF20
bool Gff4::File::ReadTemplates(const void *data, unsigned int size)
{
    ImageView view(const_cast<void *>(data), size);
    head = *static_cast<const FileHeader *>(view.data);
    unsigned int count = static_cast<const FileHeader *>(view.data)->structCount;
    templates.ReserveIfAboveSize(count);
    unsigned int index = 0;
    if (count > 0)
    {
        do
        {
            TemplateView tv;
            view.GetTemplateView(&tv, index);
            unsigned int fi = 0;
            {
                Template t;
                t.templateId = tv.GetLabel();
                t.structSize = tv.GetStructSize();
                unsigned int fieldCount = (unsigned int)tv.GetFieldCount();
                if (fieldCount > 0)
                {
                    do
                    {
                        void *value = tv.GetFieldByIndex((int)fi);
                        t.fields.push_back(*static_cast<const Field *>(value));
                        unsigned int n = t.fields.size();
                        t.fieldCount = n;
                        ++fi;
                    } while (fi < fieldCount);
                }
                templates.push_back(t);
            }
            ++index;
        } while (index < count);
    }
    return true;
}

// FUNCTION: 0x004DF060
int Gff4::File::AddBuiltTemplate(const Template *templateByValue)
{
    Template sorted = MakeSortedStruct(*templateByValue);
    unsigned int index = 0;
    unsigned int wanted = sorted.templateId;
    if (wanted != 0)
    {
        unsigned int count = templates.size();
        for (index = 0; index < count; ++index)
        {
            if (templates[index].templateId == wanted)
            {
                templates[index] = sorted;
                ExpandStructTemplates(index);
                return (int)index;
            }
        }
    }
    unsigned int found =
        FindOrAppendTemplate(templates, &static_cast<const Template &>(MakeSortedStruct(*templateByValue)));
    ExpandStructTemplates(found);
    return (int)found;
}

// FUNCTION: 0x004DF230
int Gff4::File::AddTemplate(void *templateByValue)
{
    // the built template is the call's temporary: its address is the returned
    // pointer
    return AddBuiltTemplate(&static_cast<const Template &>(BuildTemplate(*(const Template *)templateByValue)));
}

// From src/Resources/0x004DF2D0_Gff4_RootedFile_RootedFile.cpp
// FUNCTION: 0x004DF2D0
Gff4::RootedFile::RootedFile()
{
    pendingTemplates = 0;
    rootBlock = 0;
}

// From src/Resources/0x004DF2F0_Gff4_RootedFile_AddTemplate.cpp
// FUNCTION: 0x004DF2F0
int Gff4::RootedFile::AddTemplate(void *templateByValue)
{
    if (pendingTemplates == 0)
    {
        pendingTemplates = new File(*this);
    }
    return pendingTemplates->AddTemplate(templateByValue);
}

// From src/Resources/0x004DF490_Gff4_RootedFile_RootedFile.cpp
// FUNCTION: 0x004DF490
Gff4::RootedFile::~RootedFile()
{
    Reset();
}

// From src/Resources/0x004DF390_Gff4_RootedFile_Reset.cpp
// FUNCTION: 0x004DF390
void Gff4::RootedFile::Reset()
{
    File::Reset();
    File *p = pendingTemplates;
    if (p != 0)
    {
        p->templates.~ECDynArray();
        ::operator delete(p);
    }
    Block *b = rootBlock;
    pendingTemplates = 0;
    if (b != 0)
    {
        b->Clear();
        ::operator delete(b);
    }
    rootBlock = 0;
}
