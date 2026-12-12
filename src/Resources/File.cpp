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
} // namespace Gff4

extern const unsigned int DAT_00AF0F9C = 0xFFFFFFFFU;

typedef Map<unsigned int, Gff4::Block *> BlockMap;

enum TypeFlagBit
{
    ReferenceBit = 29,
    StructBit = 30,
    ListBit = 31
};

static inline unsigned char TypeFlag(unsigned int word, TypeFlagBit bit)
{
    return static_cast<unsigned char>(word >> bit) & 1;
}

static inline unsigned TypeIndex(const Gff4::TypeWord &type)
{
    return type.value & 0xffff;
}

static inline unsigned char IsGenericValue(unsigned word)
{
    return TypeFlag(word, ReferenceBit) && (word & 0xffff) == 0xffff;
}

static inline unsigned int ReadOffsetAt(Gff4::Block *block, unsigned int key)
{
    return block->ReadUint32Checked(key, Gff4::TypeWord(kFieldTypeUint32));
}

// the template's index, appended when no equal one is there
static inline unsigned int FindOrAppendTemplate(ECBase::ECDynArray<Gff4::Template> &templates,
                                                const Gff4::Template &built)
{
    unsigned int found = templates.IndexOf(built);
    if (found == 0xffffffff)
    {
        found = templates.size();
        templates.push_back(built);
    }
    return found;
}

static inline void InitializeField(Gff4::Field &field, unsigned int id, unsigned int type, unsigned int offset)
{
    memset(&field, 0, sizeof(field));
    field.label = id;
    field.typeWord = type;
    field.offset = offset;
}

static inline Gff4::File *PrepareListLayout(Gff4::Block *block, unsigned int &size, unsigned int &padding,
                                            unsigned int &alignment)
{
    Gff4::File *file = block->file;
    alignment = padding = size = 0;
    return file;
}

static inline void SetStructListRef(Gff4::BlockRef *result, Gff4::Block *block, unsigned int offset, unsigned int type)
{
    result->blockOffset = offset;
    result->block = block;
    result->offset = type;
}

using namespace Gff4;

static inline Gff4::TypeWord ElementType(const unsigned int &bits)
{
    return Gff4::TypeWord(bits);
}

static inline Gff4::TypeWord ElementType(const Gff4::TypeWord &list)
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
Gff4::Block::Block(File *file, TypeWord typeWord, char *data, unsigned int size, void *buffer)
{
    this->file = file;
    this->typeWord = typeWord.value;
    this->data = data;
    this->size = size;
    this->buffer = buffer;
    this->children = 0;
}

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

// FUNCTION: 0x004D9680
bool __cdecl Gff4::Field::LabelLess(const Field &a, const Field &b)
{
    return a.label < b.label;
}

// FUNCTION: 0x004D96A0
unsigned int Gff4::File::GetStructAlignment(TemplateView *v)
{
    unsigned int count = static_cast<unsigned int>(v->GetFieldCount());
    if (count != 0)
    {
        unsigned int index = 0;
        while (index < count)
        {
            Field *field = v->GetFieldByIndex(static_cast<int>(index));
            if (field->offset == 0)
            {
                return GetTypeAlignment(Gff4::TypeWord(field->typeWord));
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

// File forwards to these header setters. The type/version setter folds with CLCDBase::SetOrigin.
// FUNCTION: 0x00899700
void Gff4::FileHeader::SetFileTypeAndVersion(int type, int version)
{
    fileType = type;
    fileVersion = version;
}

// folded in the exe with Stub::SetDword_0x8 (0x0041CD70)
void Gff4::FileHeader::SetPlatform(int value)
{
    platform = value;
}

// FUNCTION: 0x004D9840
template <> inline __declspec(noinline) void Map<unsigned int, Gff4::Block *>::Begin(Iterator &first) const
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

// FUNCTION: 0x004D9CF0
Gff4::TemplateView Gff4::Template::GetView()
{
    std::vector<Field> &v = fields;
    Field *start = v.size() != 0 ? &*v.begin() : 0;
    TemplateView view;
    view.record = this;
    view.fields = start;
    view.imageBase = 0;
    view.imageSize = 0;
    return view;
}

// FUNCTION: 0x004D9D50
Gff4::TemplateView *Gff4::File::GetTemplateView(TemplateView *out, unsigned int index)
{
    TemplateView result = templates[index].GetView();
    *out = result;
    return out;
}

// FUNCTION: 0x004D9DB0
bool Gff4::Block::FindChild(unsigned int offset, Block **child)
{
    Block *result = 0;
    if (children)
    {
        Map<unsigned int, Block *>::Iterator i = children->TryFind(offset);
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
        found = children->TryFind(offset);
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
        unsigned char hiA = static_cast<unsigned char>(typeA.value >> 30);
        if ((hiA & 1) == 0)
        {
            break;
        }
        unsigned char hiB = static_cast<unsigned char>(typeB.value >> 30);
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

// FUNCTION: 0x004D9F30
unsigned int Gff4::BlockRef::GetStructLabel()
{
    Gff4::TemplateView buf;
    Gff4::File *f = block->file;
    Gff4::TemplateView *v = f->GetTemplateViewRef(&buf, offset);
    return v->GetLabel();
}

// FUNCTION: 0x004D9F60
Gff4::Field *Gff4::BlockRef::GetField(unsigned int id)
{
    Gff4::TemplateView buf;
    Gff4::File *file = block->file;
    return file->GetTemplateViewRef(&buf, offset)->FindFieldById(id);
}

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
        unsigned char isStruct = static_cast<unsigned char>(fieldId >> 30);
        if (isStruct & 1)
        {
            unsigned int fieldOffset = GetFieldOffset(field);
            fieldId &= 0xbfffffff;
            return BlockRef(block, fieldOffset + blockOffset, TypeWord(fieldId));
        }
    }
    return BlockRef(0, 0, TypeWord(0));
}

// FUNCTION: 0x004DA040
Gff4::BlockRef *Gff4::BlockRef::GetStructListField(BlockRef *out, unsigned int id)
{
    Gff4::TemplateView view;
    Gff4::File *file = block->file;
    Gff4::Field *field = file->GetTemplateViewRef(&view, offset)->FindFieldById(id);
    if (field != 0)
    {
        unsigned int flags = field->typeWord;
        bool hi = ((flags >> 31) & 1) != 0;
        bool mid = ((flags >> 30) & 1) != 0;
        if (hi && mid)
        {
            (out)->BlockRef::BlockRef(block, GetFieldOffset(field) + blockOffset,
                                      TypeWord(field->typeWord & 0x7fffffff));
            return out;
        }
    }
    out->block = 0;
    out->blockOffset = 0;
    out->offset = 0;
    return out;
}

// FUNCTION: 0x004DA0C0
Gff4::GenericBlockRef Gff4::BlockRef::GetGenericRefField(unsigned int fieldId)
{
    Gff4::TemplateView view;
    Gff4::File *file = block->file;
    Gff4::Field *field = file->GetTemplateViewRef(&view, offset)->FindFieldById(fieldId);
    if (field != 0)
    {
        unsigned char hi = static_cast<unsigned char>(field->typeWord >> 29);
        if ((hi & 1) != 0 && (field->typeWord & 0xffff) == 0xffff)
        {
            return Gff4::GenericBlockRef(GetFieldOffset(field) + blockOffset, block);
        }
    }
    return Gff4::GenericBlockRef();
}

// FUNCTION: 0x004DA130
Gff4::BlockRef *Gff4::BlockRef::GetGenericListField(BlockRef *out, unsigned int id)
{
    Gff4::TemplateView view;
    Gff4::File *file = block->file;
    Gff4::Field *field = file->GetTemplateViewRef(&view, offset)->FindFieldById(id);
    if (field)
    {
        unsigned int flags = field->typeWord;
        if (TypeFlag(flags, ListBit) && IsGenericValue(flags))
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

// FUNCTION: 0x004DA1C0
Gff4::GenericBlockRef Gff4::BlockRef::GetGenericListElement(unsigned int index)
{
    Gff4::Block *found = 0;
    if (block->FindChild(blockOffset, &found))
    {
        return Gff4::GenericBlockRef(index * 8 + 4, found);
    }
    return Gff4::GenericBlockRef();
}

static inline Gff4::TemplateView MakeTemplateView(Gff4::Template &entry)
{
    Gff4::TemplateView view;
    std::vector<Gff4::Field> &v = entry.fields;
    view.record = &entry;
    view.fields = v.size() != 0 ? &*v.begin() : 0;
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
    FileHeader *header = static_cast<FileHeader *>(out);
    *header = head;
    void *records = header + 1;
    TemplateRecord *entry = static_cast<TemplateRecord *>(records);
    void *fields = static_cast<char *>(out) + sizeof(FileHeader) + count * sizeof(TemplateRecord);
    Field *cursor = static_cast<Field *>(fields);
    for (unsigned int i = 0; i < count; ++i)
    {
        TemplateView v = MakeTemplateView(templates[i]);
        *entry = *v.record;
        void *fieldStart = cursor;
        entry->fieldOffset = static_cast<char *>(fieldStart) - static_cast<char *>(out);
        unsigned int fieldCount = static_cast<unsigned int>(v.GetFieldCount());
        for (unsigned int j = 0; j < fieldCount; ++j)
        {
            *cursor++ = *v.GetFieldByIndex(j);
        }
        ++entry;
    }
    return true;
}

// FUNCTION: 0x004DA5C0
unsigned int Gff4::File::GetTypeAlignment(TypeWord typeWord)
{
    TemplateView buf;
    if (!TypeFlag(typeWord, ListBit))
    {
        if (!TypeFlag(typeWord, ReferenceBit))
        {
            if (TypeFlag(typeWord, StructBit))
            {
                TemplateView *view = GetTemplateView(&buf, typeWord.value & 0xffff);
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
    if (TypeFlag(typeWord, ListBit))
    {
        return 4;
    }
    if (TypeFlag(typeWord, ReferenceBit))
    {
        return TypeIndex(typeWord) == 0xffff ? 8 : 4;
    }
    unsigned short idx = static_cast<unsigned short>(typeWord.value);
    if (TypeFlag(typeWord, StructBit))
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
        if (label == static_cast<unsigned int>(MakeTemplateView(templates[i]).GetLabel()))
        {
            return static_cast<int>(i);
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
        unsigned int label = static_cast<unsigned int>(buf.GetLabel());
        unsigned int r = static_cast<unsigned int>(dstFile->FindTemplateByLabel(label));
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

// FUNCTION: 0x004DA8E0
inline __declspec(noinline) bool Gff4::File::GetTypeLayout(File *file, TypeWord typeWord, unsigned int count,
                                                           unsigned int offset, unsigned int *outSize,
                                                           unsigned int *outPadded, unsigned int *outAlign)
{
    unsigned int pad = 0;
    unsigned int align = 0;
    unsigned int base = pad;
    unsigned int size;
    unsigned char flag = static_cast<unsigned char>(typeWord.value >> 31);
    if (typeWord.value != kFieldTypeString && !(flag & 1))
    {
        size = file->GetTypeSize(typeWord);
        align = file->GetTypeAlignment(typeWord);
    }
    else
    {
        unsigned int elementSize = 0;
        base = 4;
        if (typeWord.value == kFieldTypeString)
        {
            elementSize = 2;
            align = 2;
        }
        else if (TypeFlag(typeWord, ListBit))
        {
            elementSize = file->GetTypeSize(TypeWord(typeWord.value & 0x7fffffff));
            align = file->GetTypeAlignment(TypeWord(typeWord.value & 0x7fffffff));
        }
        size = elementSize * count + base;
        pad = (0u - offset) & 3;
    }
    *outSize = size;
    *outPadded = (align - (pad + base + offset) % align) % align + pad;
    *outAlign = align;
    return true;
}

// FUNCTION: 0x004DA9B0
Gff4::Block *Gff4::File::NewBlock(File *ctx, TypeWord typeWord, unsigned int count, const void *data)
{
    unsigned int size = 0;
    unsigned int padded = 0;
    unsigned int align = 0;
    GetTypeLayout(ctx, typeWord, count, 0, &size, &padded, &align);

    unsigned int total = size + padded;
    int poolId = 0;
    if (align != 0)
    {
        align = static_cast<int>(align) >> 1;
        while (static_cast<int>(align) > 0)
        {
            align = static_cast<int>(align) >> 1;
            ++poolId;
        }
    }

    void *buffer = ECMemory::AllocateSwapped(poolId, total);
    char *blockData = static_cast<char *>(buffer) + padded;
    memset(buffer, 0xff, total);

    Block *block = new Block(this, typeWord, blockData, size, buffer);
    if (TypeFlag(typeWord, ListBit) || typeWord.value == kFieldTypeString)
    {
        memcpy(blockData, &count, sizeof(count));
        blockData += 4;
        size -= 4;
    }
    if (data != 0)
    {
        memcpy(blockData, data, size);
    }
    return block;
}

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
        char *p = data + offset;
        for (unsigned int i = 0; i < length; ++i, ++p)
        {
            if (static_cast<unsigned char>(*p) != 0xff)
                return false;
        }
    }
    typedef Map<unsigned int, Block *> Children;
    Children *owner = children;
    if (owner)
    {
        Children::Iterator i = owner->Begin();
        for (; i.valid; children->Next(i))
        {
            unsigned int key = children->Key(i);
            if (key >= offset && key < offset + length)
                return false;
        }
    }
    return true;
}

inline bool Gff4::File::FieldOrder::operator()(const Field &a, const Field &b)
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
    BlockMap *children = block->children;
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
        if (typeWord == kFieldTypeString || (static_cast<unsigned char>(typeWord >> 31) & 1))
        {
            count = block->ReadUint32Checked(0, TypeWord(kFieldTypeUint32));
        }

        unsigned int size = 0;
        unsigned int padding = 0;
        unsigned int alignment;
        GetTypeLayout(this, TypeWord(typeWord), count, base, &size, &padding, &alignment);
        *outStart = base + padding;
        *outEnd = *outStart + size;
    }

    BlockMap *children = block->children;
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
Gff4::Block *Gff4::File::NewBlockFwd(TypeWord typeWord, unsigned int count, const void *data)
{
    return NewBlock(this, typeWord, count, data);
}

// FUNCTION: 0x004DB100
bool Gff4::File::IsBlockSizeValid(Block *block)
{
    unsigned int typeWord = block->typeWord;
    unsigned int expectedSize;
    if (typeWord == kFieldTypeString)
    {
        expectedSize = block->ReadUint32Checked(0, TypeWord(kFieldTypeUint32)) * 2 + 4;
        GetTypeAlignmentFwd(TypeWord(typeWord));
    }
    else if (static_cast<unsigned char>(typeWord >> 31) & 1)
    {
        typeWord &= 0x7fffffff;
        unsigned int count = block->ReadUint32Checked(0, TypeWord(kFieldTypeUint32));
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

    BlockMap *children = block->children;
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

// FUNCTION: 0x004DB240
bool Gff4::BlockRef::IsFieldUnset(unsigned int id)
{
    Gff4::TemplateView view;
    block->file->GetTemplateViewRef(&view, offset);
    Gff4::Field *field = view.FindFieldById(id);
    if (field != 0)
    {
        return block->IsUnset(GetFieldOffset(field) + blockOffset, TypeWord(field->typeWord));
    }
    return true;
}

// FUNCTION: 0x004DB2A0
unsigned int Gff4::BlockRef::GetListCount()
{
    Block *child = 0;
    if (block->FindChild(blockOffset, &child))
    {
        return child->ReadUint32Checked(0, TypeWord(kFieldTypeUint32));
    }
    return 0;
}

// FUNCTION: 0x004DB2E0
Gff4::BlockRef *Gff4::BlockRef::GetStructListElement(BlockRef *out, unsigned int index)
{
    Block *volatile child = 0;
    if (block->FindChild(blockOffset, const_cast<Block **>(&child)))
    {
        int size = block->file->GetTypeSizeFwd(TypeWord(offset));
        SetStructListRef(out, child, size * index + 4, offset & 0xbfffffff);
        return out;
    }
    out->block = 0;
    out->blockOffset = 0;
    out->offset = 0;
    return out;
}

// FUNCTION: 0x004DB360
unsigned int *Gff4::GenericBlockRef::ReadDword(unsigned int *out)
{
    unsigned int v = block->ReadUint32Checked(offset, TypeWord(kFieldTypeUint32));
    *out = v;
    return out;
}

// FUNCTION: 0x004DB5B0
bool Gff4::RootedFile::IsRootBlockValid()
{
    return IsBlockSizeValid(rootBlock);
}

// FUNCTION: 0x004DB5C0 Map<unsigned int,Gff4::Block *>::EraseAndAdvance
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
    output.Resize(end + headerSize, 0xff);
    WriteHeader(output.Begin());
    WriteBlock(rootBlock, 0, output.Begin() + headerSize, end);
    return true;
}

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
        ChildMap::Iterator result = children->TryFind(offset);
        if (result.valid)
        {
            *child = result.it->second;
            children->entries.erase(result.it);
        }
        if (children->entries.size() == 0)
        {
            delete children;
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
        Children::Iterator i = children->Begin();
        if (i.valid)
        {
            for (;;)
            {
                bool cur = i.valid;
                Block *child = children->Value(i);
                if (child)
                {
                    child->Clear();
                    delete child;
                }
                Children::Tree *t = &children->entries;
                if (!cur)
                    break;
                ++i.it;
                if (i.it == t->end() || !i.valid)
                    break;
            }
        }
        delete children;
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

    ChildMap *map = children;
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
                children->ValueOrDefault(found) = child;
                goto writeOffset;
            }
            children->entries.erase(found.it);
            if (children->entries.empty())
            {
                delete children;
                children = 0;
            }
        }
        else
        {
            if (child)
                children->entries.insert(ChildMap::Tree::value_type(offset, child));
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
            ChildMap::Iterator result = this->children->TryFind(offset);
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
            this->children->entries.erase(it);
        }
        if (this->children->entries.size() == 0)
        {
            delete this->children;
            this->children = 0;
        }
    }
    WriteUint32(offset, &DAT_00AF0F9C);
    return true;
}

static inline void AssignBlockMapIterator(BlockMap::Iterator &dst, const BlockMap::Iterator &src)
{
    dst.it = src.it;
    dst.valid = src.valid;
}

// FUNCTION: 0x004DC750
bool Gff4::Block::ResizeData(unsigned int newSize, unsigned int prefix, unsigned int alignment)
{
    char *oldData = data;
    unsigned int oldSize = size;
    char *oldBuffer = static_cast<char *>(buffer);
    if (oldSize != newSize || oldData - oldBuffer != prefix || reinterpret_cast<size_t>(oldBuffer) % alignment != 0)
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
            BlockMap::Iterator i = children->Begin();
            while (i.valid)
            {
                if (children->Key(i) >= newSize)
                {
                    Block *child = children->Value(i);
                    if (child)
                    {
                        child->Clear();
                        delete child;
                    }
                    AssignBlockMapIterator(i, children->EraseAndAdvance(i));
                }
                else
                {
                    children->Next(i);
                }
            }
            if (children->entries.size() == 0)
            {
                delete children;
                children = 0;
            }
        }
    }
    return true;
}

static inline bool OffsetInRange(int offset, unsigned int size)
{
    return offset >= 0 && static_cast<unsigned int>(offset) < size;
}

// The part of ShiftData behind its first test. It is a function of its own in the original: ShiftData's
// `return false` block sits right after the `pos` test (the other two tests jump back to it), and the first
// `delete children` below is expanded while the second is a call, which VC8 decides from the number of branches above
// each inside the function that holds them (one early return and `if (children)` here).
static __forceinline bool ShiftRange(Gff4::Block *block, unsigned int pos, int delta)
{
    unsigned int end = pos + delta;
    if (!OffsetInRange(end, block->size))
        return false;
    char *src = block->data + pos;
    char *dst = src + delta;
    unsigned int count = abs(delta);
    unsigned int moved;
    if (dst > src)
    {
        moved = block->size - pos - count;
        memmove(dst, src, moved);
        memset(src, 0xff, count);
    }
    else
    {
        moved = block->size - pos;
        memmove(dst, src, moved);
        memset(dst + moved, 0xff, count);
    }
    if (block->children)
    {
        Map<unsigned int, Gff4::Block *> *kept = new Map<unsigned int, Gff4::Block *>(0);
        BlockMap::Iterator i;
        block->children->Begin(i);
        while (i.valid)
        {
            unsigned int key = block->children->Key(i);
            if (key < pos && key < end)
            {
                kept->Insert(key, block->children->ValueOrDefault(i));
            }
            else if (key >= pos && key < pos + moved)
            {
                kept->Insert(key + delta, block->children->ValueOrDefault(i));
            }
            else
            {
                Gff4::Block *child = block->children->ValueOrDefault(i);
                if (child)
                {
                    child->Clear();
                    delete child;
                }
            }
            block->children->Next(i);
        }
        delete block->children;
        block->children = kept;
        if (kept->entries.empty())
        {
            delete kept;
            block->children = 0;
        }
    }
    return true;
}

// FUNCTION: 0x004DC930
bool Gff4::Block::ShiftData(unsigned int pos, int delta)
{
    if (pos >= size)
        return false;
    return ShiftRange(this, pos, delta);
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
        (TypeFlag(source, StructBit) && TypeFlag(target, StructBit) &&
         reference == (TypeFlag(target, ReferenceBit) != 0) && TypeFlag(source, ListBit) == TypeFlag(target, ListBit) &&
         StructTypesMatch(sourceFile, source, targetFile, target))
            ? 1
            : 0;
    if (compatible)
    {
        unsigned int count = 0;
        bool isList = TypeFlag(source, ListBit);
        if (isList)
            count = block->ReadUint32Checked(0, TypeWord(kFieldTypeUint32));
        // VC8 reloads the stored count for the layout calculation.
        unsigned int size = 0, padded = 0, align = 0;
        GetTypeLayout(targetFile, target, count, 0, &size, &padded, &align);
        unsigned int total = size + padded;
        int pool = 0;
        if (align != 0)
        {
            align = static_cast<int>(align) >> 1;
            while (static_cast<int>(align) > 0)
            {
                align = static_cast<int>(align) >> 1;
                ++pool;
            }
        }
        void *buffer = ECMemory::AllocateSwapped(pool, total);
        char *data = static_cast<char *>(buffer) + padded;
        memset(buffer, 0xff, total);
        Block *converted = new Block(this, target, data, size, buffer);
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

static inline const Gff4::Field *FindCorrespondingField(Gff4::TemplateView &view, const Gff4::Field &field)
{
    unsigned id = field.label;
    return view.FindFieldById(id);
}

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
    if (static_cast<unsigned char>(dstType.IsGenericReference()) && !dstList && result)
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
    unsigned char srcList = TypeFlag(srcType, ListBit);
    if (!srcList && !IsGenericValue(srcType.value) && !TypeFlag(srcType, ReferenceBit))
    {
        unsigned dstWord = dstType.value;
        if (TypeFlag(srcType.value, StructBit))
        {
            if (TypeFlag(dstWord, StructBit) && !TypeFlag(dstWord, ListBit) && !TypeFlag(dstWord, ReferenceBit) &&
                StructTypesMatch(srcFile, srcType, dstFile, dstType))
            {
                srcFile->GetTemplateView(&srcView, srcType.value & 0xffff);
                dstFile->GetTemplateView(&dstView, dstWord & 0xffff);
                unsigned count = srcView.GetFieldCount();
                unsigned i = 0;
                if (i < count)
                {
                    do
                    {
                        const Field &from = *srcView.GetFieldByIndex(i);
                        const Field *__restrict to = FindCorrespondingField(dstView, from);
                        if (to)
                        {
                            unsigned fromType = from.typeWord, toType = to->typeWord;
                            unsigned fromOffset = from.offset, toOffset = to->offset;
                            _ReadBarrier();
                            const unsigned fromAbsolute = srcOffset + fromOffset;
                            const unsigned toAbsolute = dstOffset + toOffset;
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
            memcpy(dst->data + dstOffset, src->data + srcOffset, size);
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
        unsigned char dstList = TypeFlag(dstWord, ListBit);
        if (srcList == dstList)
        {
            unsigned char srcReference = (srcType.value >> 29) & 1;
            int srcGeneric = srcReference && (srcType.value & 0xffff) == 0xffff;
            unsigned char dstReference = TypeFlag(dstWord, ReferenceBit);
            int dstGeneric = dstReference && (dstWord & 0xffff) == 0xffff;
            if (static_cast<unsigned char>(srcGeneric) == static_cast<unsigned char>(dstGeneric) &&
                srcReference == dstReference &&
                (!TypeFlag(srcType, StructBit) || StructTypesMatch(srcFile, srcType, dstFile, dstType)))
            {
                bool valid = true;
                unsigned translated = dstWord;
                unsigned childOffset = dstOffset;
                unsigned target = dstWord, input = srcOffset;
                if (!srcList)
                {
                    if (static_cast<unsigned char>(srcType.IsGenericReference()))
                    {
                        unsigned actualType = src->ReadUint32Checked(input, srcType);
                        if (TypeFlag(actualType, StructBit))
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
bool Gff4::File::ReadBlockFromImage(const char *source, unsigned int limit, unsigned int offset,
                                    Gff4::TypeWord typeWord, Gff4::Block **out)
{
    const char *image = source;
    const TypeWord tw = typeWord;
    unsigned int pos = offset;
    if (pos <= limit)
    {
        unsigned int count = 0;
        Gff4::Block *block = 0;
        if (tw.value == kFieldTypeString || TypeFlag(tw, ListBit))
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
            char *data = static_cast<char *>(base) + padding;
            memset(base, 0xff, total);
            memcpy(data, image + pos, copySize);
            block = new Block(this, tw, data, copySize, base);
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
            else if (TypeFlag(tw, StructBit) && !ReadValueFromImage(image, limit, block, 0, tw))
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
// FUNCTION: 0x004DF3E0
bool Gff4::RootedFile::Load(const void *volatile image, unsigned int size)
{
    void *data = const_cast<void *>(image);
    ImageView view(data, size);
    if (!view.IsValid())
    {
        return false;
    }
    else
    {
        Reset();
        bool ok = ReadTemplates(static_cast<FileHeader *>(data), size);
        Block *out = 0;
        if (ok)
        {
            unsigned int hdr = view.data->dataOffset;
            TemplateView tv;
            view.GetTemplateView(&tv, 0);
            unsigned int label = static_cast<unsigned int>(tv.GetLabel());
            ok = ReadBlockFromImage(static_cast<const char *>(data) + hdr, size - hdr, 0, TypeWord(label | 0x40000000),
                                    &out);
            if (ok)
            {
                rootBlock = out;
            }
        }
        return ok;
    }
}

namespace Gff4
{
static inline TypeWord ReadFieldTypeWord(const Field *field)
{
    return TypeWord(field->typeWord);
}

static inline unsigned ReadFieldOffset(const Field *field, unsigned base)
{
    return base + field->offset;
}

} // namespace Gff4

// FUNCTION: 0x004DD520
bool Gff4::File::ReadValueFromImage(const char *image, unsigned size, Block *block, unsigned base, TypeWord typeWord)
{
    if (TypeFlag(typeWord, ListBit) || IsGenericValue(typeWord) || TypeFlag(typeWord, ReferenceBit) ||
        typeWord.value == kFieldTypeString)
    {
        unsigned offset = base;
        TypeWord type = typeWord;
        if (!TypeFlag(typeWord, ListBit))
        {
            if (IsGenericValue(typeWord))
            {
                type = block->ReadUint32Checked(offset, typeWord);
                offset += 4;
            }
            else if (TypeFlag(typeWord, ReferenceBit))
            {
                type = typeWord.value & 0xdfffffff;
            }
            else if (typeWord.value != kFieldTypeString)
            {
                return false;
            }
        }
        unsigned imageOffset = block->ReadUint32Checked(offset, kFieldTypeUint32);
        if (imageOffset != 0xffffffff)
        {
            Block *child = 0;
            if (!ReadBlockFromImage(image, size, imageOffset, type, &child) || !block->SetChild(offset, child))
                return false;
        }
    }
    else if (typeWord.value == kFieldTypeTlkString)
    {
        unsigned offset = base + 4;
        unsigned imageOffset = block->ReadUint32Checked(offset, kFieldTypeTlkString);
        if (imageOffset != 0 && imageOffset != 0xffffffff)
        {
            Block *child = 0;
            if (!ReadBlockFromImage(image, size, imageOffset, kFieldTypeString, &child) ||
                !block->SetChild(offset, child))
                return false;
        }
    }
    else if (TypeFlag(typeWord, StructBit))
    {
        TemplateView view;
        GetTemplateViewRef(&view, typeWord.value & 0xffff);
        unsigned count = static_cast<unsigned>(view.GetFieldCount());
        unsigned fieldBase = base;
        for (unsigned i = 0; i < count; ++i)
        {
            Field *field = view.GetFieldByIndex(static_cast<int>(i));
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
            Gff4::Block *target = child;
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
        unsigned int count = child->ReadUint32Checked(0, TypeWord(kFieldTypeUint32));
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

// FUNCTION: 0x004DD910
Gff4::BlockRef *Gff4::BlockRef::AppendStructListElement(BlockRef *outRef)
{
    unsigned int n = GetListCount();
    n = n + 1;
    ResizeList(n);
    GetStructListElement(outRef, n);
    return outRef;
}

// FUNCTION: 0x004DD940
void Gff4::GenericBlockRef::NewStructBlock(unsigned int structType)
{
    unsigned int typeWord = structType | 0x40000000;
    Block *child = block->file->NewBlockFwd(TypeWord(typeWord), 0, 0);
    block->SetChild(offset + 4, child);
    structType = typeWord;
    block->WriteUint32(offset, &structType);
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
            unsigned int alignment = GetTypeAlignment(ElementType(field.typeWord));
            total += (alignment - total % alignment) % alignment;
            field.offset = total;
            total += GetTypeSize(ElementType(field.typeWord));
            ++i;
        } while (i < value.fieldCount);
    }

    if (value.fieldCount)
    {
        Field &firstField = value.fields[0];
        unsigned int alignment = GetTypeAlignment(ElementType(firstField.typeWord));
        total += (alignment - total % alignment) % alignment;
    }

    Field *data = const_cast<Field *>(value.fields.GetData());
    TemplateView view;
    view.imageBase = 0;
    view.imageSize = 0;
    view.record = &value;
    view.fields = data;

    Template result;
    ECBase::ECDynArray<Field> &fields = result.fields;
    result.templateId = view.GetLabel();
    result.structSize = total;
    for (unsigned int j = 0; j < static_cast<unsigned int>(view.GetFieldCount()); ++j)
    {
        Field *source = view.GetFieldByIndex(j);
        Field field;
        InitializeField(field, source->label, source->typeWord, source->offset);
        fields.push_back(field);
        result.fieldCount = result.fields.size();
    }
    return result;
}

static inline Gff4::FieldType FieldTypeFromWord(const unsigned int &bits)
{
    return Gff4::FieldType(bits);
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
                Field *binding = view.GetFieldByIndex(j);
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
                        Field *field = view.GetFieldByIndex(k);
                        local.AddField(field->label, FieldTypeFromWord(field->typeWord));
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

// FUNCTION: 0x004DE340 ECBase::ECDynArray<Gff4::Template>::ECDynArray
// FUNCTION: 0x004DE3A0 ECBase::ECDynArray<Gff4::Template>::operator=
// FUNCTION: 0x004DE3C0 std::vector<Gff4::Template>::reserve

// FUNCTION: 0x004DE780
int Gff4::File::SetRootTemplate(const Template &value)
{
    templates[0] = MakeSortedStruct(value);
    ExpandStructTemplates(0);
    return 0;
}

// FUNCTION: 0x004DE870 ECBase::ECDynArray<Gff4::Template>::ReserveIfAboveSize

// FUNCTION: 0x004DEA20
int Gff4::File::DefineRootTemplate(const Template &value)
{
    return SetRootTemplate(BuildTemplate(value));
}

// FUNCTION: 0x004DEAC0
int Gff4::RootedFile::DefineRootTemplate(void *templateByValue)
{
    if (pendingTemplates == 0)
    {
        pendingTemplates = new File(*this);
    }
    return pendingTemplates->DefineRootTemplate(*static_cast<const Template *>(templateByValue));
}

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
                delete p;
            }
            pendingTemplates = 0;
            return ok;
        }
        head = pending->head;
        templates = pending->templates;
        File *p = pendingTemplates;
        if (p != 0)
        {
            delete p;
        }
        pendingTemplates = 0;
        rootBlock = NewBlock(this, 0x40000000, 0, 0);
        return true;
    }
    return false;
}

// FUNCTION: 0x004DEC40 std::vector<Gff4::Template>::push_back
// FUNCTION: 0x004DECD0 ECBase::ECDynArray<Gff4::Template>::ECDynArray
// FUNCTION: 0x004DED50 ECBase::ECDynArray<Gff4::Template>::Clear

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
bool Gff4::File::ReadTemplates(FileHeader *data, unsigned int size)
{
    ImageView view(data, size);
    head = *view.data;
    unsigned int count = view.data->structCount;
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
                unsigned int fieldCount = static_cast<unsigned int>(tv.GetFieldCount());
                if (fieldCount > 0)
                {
                    do
                    {
                        Field *value = tv.GetFieldByIndex(static_cast<int>(fi));
                        t.fields.push_back(*value);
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
int Gff4::File::AddBuiltTemplate(const Template &value)
{
    Template sorted = MakeSortedStruct(value);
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
                return static_cast<int>(index);
            }
        }
    }
    unsigned int found = FindOrAppendTemplate(templates, MakeSortedStruct(value));
    ExpandStructTemplates(found);
    return static_cast<int>(found);
}

// FUNCTION: 0x004DF230
int Gff4::File::AddTemplate(const Template &value)
{
    return AddBuiltTemplate(BuildTemplate(value));
}

// FUNCTION: 0x004DF2D0
Gff4::RootedFile::RootedFile()
{
    pendingTemplates = 0;
    rootBlock = 0;
}

// FUNCTION: 0x004DF2F0
int Gff4::RootedFile::AddTemplate(void *templateByValue)
{
    if (pendingTemplates == 0)
    {
        pendingTemplates = new File(*this);
    }
    return pendingTemplates->AddTemplate(*static_cast<const Template *>(templateByValue));
}

// FUNCTION: 0x004DF490
Gff4::RootedFile::~RootedFile()
{
    Reset();
}

// FUNCTION: 0x004DF390
void Gff4::RootedFile::Reset()
{
    File::Reset();
    File *p = pendingTemplates;
    if (p != 0)
    {
        delete p;
    }
    Block *b = rootBlock;
    pendingTemplates = 0;
    if (b != 0)
    {
        b->Clear();
        delete b;
    }
    rootBlock = 0;
}
