#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadBarrier, _ReadWriteBarrier)
#include "Gff4/File.h"
#include "Gff4/TypeWord.h"
#include "Gff4/Template.h"
#include "Gff4/TemplateView.h"
#include "Gff4/Field.h"
#include "Gff4/Block.h"
#include "ECBase/ECDynArray.h"
#include "ECMemory/Pools.h"
#include "Map.h"
#include "Stub.h"
#include "CLCDBase.h"
#include <string.h>
#include <algorithm>

namespace Gff4
{
unsigned int __cdecl GetPrimitiveAlignment(unsigned int type);
unsigned int __cdecl GetPrimitiveSize(unsigned int type);
} // namespace Gff4

extern const unsigned int DAT_00AF0F9C;

namespace
{
typedef Map<unsigned int, Gff4::Block *> BlockMap;
}

static __forceinline Gff4::TemplateView MakeTemplateView(const Gff4::Template &t)
{
    Gff4::TemplateView v;
    v.imageBase = 0;
    v.imageSize = 0;
    v.record = reinterpret_cast<Gff4::TemplateRecord *>(const_cast<Gff4::Template *>(&t));
    v.fields = const_cast<Gff4::Field *>(t.fields.GetData());
    return v;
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
    // the linker folded this with CLCDBase::SetOrigin(int, int): the same two
    // stores at +0x0C and +0x10
    reinterpret_cast<CLCDBase *>(this)->CLCDBase::SetOrigin(type, version);
}

// FUNCTION: 0x004D9830
void Gff4::File::SetPlatform(int platform)
{
    reinterpret_cast<Stub *>(this)->SetDword_0x8(platform);
}

// FUNCTION: 0x004D9D50
Gff4::TemplateView *Gff4::File::GetTemplateView(TemplateView *out, unsigned int index)
{
    View result = templates[index].GetView();
    *reinterpret_cast<View *>(out) = result;
    return out;
}

// FUNCTION: 0x004D9F10
Gff4::TemplateView *Gff4::File::GetTemplateViewRef(TemplateView *out, unsigned int index)
{
    GetTemplateView(out, index);
    return out;
}

static __forceinline Gff4::TemplateView MakeTemplateView(Gff4::Template &entry)
{
    Gff4::TemplateView view;
    view.record = reinterpret_cast<Gff4::TemplateRecord *>(&entry);
    view.fields = const_cast<Gff4::Field *>(entry.fields.GetData());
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
    TemplateRecord *entry = reinterpret_cast<TemplateRecord *>(static_cast<char *>(out) + sizeof(FileHeader));
    Field *cursor =
        reinterpret_cast<Field *>(static_cast<char *>(out) + sizeof(FileHeader) + count * sizeof(TemplateRecord));
    for (unsigned int i = 0; i < count; ++i)
    {
        TemplateView v = MakeTemplateView(templates[i]);
        *entry = *v.record;
        entry->fieldOffset = static_cast<int>(reinterpret_cast<char *>(cursor) - static_cast<char *>(out));
        unsigned int fieldCount = static_cast<unsigned int>(v.GetFieldCount());
        for (unsigned int j = 0; j < fieldCount; ++j)
        {
            *cursor = *static_cast<Field *>(v.GetFieldByIndex(j));
            ++cursor;
        }
        ++entry;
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
bool Gff4::File::GetTypeLayout(File *file, TypeWord typeWord, unsigned int count, unsigned int offset,
                               unsigned int *outSize, unsigned int *outPadded, unsigned int *outAlign)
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

    BlockMap *children = reinterpret_cast<BlockMap *>(block->children);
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
bool Gff4::File::GetTypeLayoutFwd(TypeWord typeWord, unsigned int count, unsigned int offset, unsigned int *outSize,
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

// Gff4::TypeWord::IsGenericReference (0x004D9480, matched in src/Resources/TypeWord.cpp): its body
// sits ahead of ConvertValue in the original unit; with it visible VC8 keeps srcType in a register.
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
            count = *reinterpret_cast<const unsigned int *>(image + pos);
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

// FUNCTION: 0x004DDC70 Gff4::File::~File
void EmitFileDestructor(Gff4::File *file)
{
    file->Gff4::File::~File();
}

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
                if (*reinterpret_cast<const unsigned short *>(&binding->typeWord) == templateIndex &&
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

// FUNCTION: 0x004DE780
int Gff4::File::SetRootTemplate(void *templateByValue)
{
    templates[0] = MakeSortedStruct(*(const Template *)templateByValue);
    ExpandStructTemplates(0);
    return 0;
}

// FUNCTION: 0x004DEA20
int Gff4::File::DefineRootTemplate(void *templateByValue)
{
    return SetRootTemplate(
        const_cast<Template *>(&static_cast<const Template &>(BuildTemplate(*(const Template *)templateByValue))));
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

// FUNCTION: 0x007025B0
void *Gff4::File::NewInt32Value(const int *value)
{
    Block *block = NewBlockFwd(TypeWord(5), 0, 0);
    block->WriteUint32(0, (unsigned int *)value);
    return block;
}

// FUNCTION: 0x007025E0
void *Gff4::File::NewFloatValue(const float *value)
{
    Gff4::Field *f = (Gff4::Field *)NewBlockFwd(Gff4::TypeWord(8), 0, 0);
    f->StoreFloat(0, (float *)value);
    return f;
}

// FUNCTION: 0x007028A0
void *Gff4::File::NewUInt32Value(const unsigned int *value)
{
    Block *block = NewBlockFwd(TypeWord(4), 0, 0);
    block->WriteUint32(0, value);
    return block;
}

// FUNCTION: 0x00A2B720
Gff4::Template Gff4::File::MakeSortedStruct(Template def)
{
    std::sort(def.fields.begin(), def.fields.end(), (bool (*)(const Field &, const Field &))Field::LabelLess);
    if (!def.structSize)
        def.structSize = 1;
    return def;
}

// The template-array reserve wrapper calls VC8 reserve only above the current count.
// FUNCTION: 0x004DE870
template <> inline __declspec(noinline) void ECBase::ECDynArray<Gff4::Template>::ReserveIfAboveSize(unsigned int count)
{
    if (count > size())
        reserve(count);
}

#include "Gff4/ImageView.h"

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

static __forceinline void DestroyBlock(Gff4::Block *block)
{
    if (block)
    {
        block->Clear();
        delete block;
    }
}

static __forceinline bool FinishConversion(Gff4::Block *source, Gff4::Block *converted, Gff4::Block **out)
{
    DestroyBlock(source);
    *out = converted;
    return true;
}

static __forceinline Gff4::TypeWord ElementType(const Gff4::TypeWord &list)
{
    return Gff4::TypeWord(list.value & 0x7fffffff);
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
                    DestroyBlock(converted);
                    DestroyBlock(block);
                    return false;
                }
            }
            return FinishConversion(block, converted, out);
        }
        if (!ConvertValue(sourceFile, block, 0, source, targetFile, converted, 0, target))
        {
            DestroyBlock(converted);
            DestroyBlock(block);
            return false;
        }
        return FinishConversion(block, converted, out);
    }
    DestroyBlock(block);
    *out = 0;
    return true;
}

// FUNCTION: 0x004DE3C0 std::vector<Gff4::Template>::reserve

// FUNCTION: 0x004DEC40 std::vector<Gff4::Template>::push_back
