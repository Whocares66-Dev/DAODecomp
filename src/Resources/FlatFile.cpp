// The original translation unit of the object 0x00A2AEB0..0x00A2C4F0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Gff4/FlatFile.h"
#include <wchar.h>
#include "Gff4/Field.h"
#include "Gff4/FlatRef.h"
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

#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadBarrier, _ReadWriteBarrier)
#include "Gff4/File.h"
#include "Gff4/Template.h"
#include "Gff4/TemplateView.h"
#include "Gff4/Block.h"
#include "ECBase/ECDynArray.h"
#include "ECMemory/Pools.h"
#include "Map.h"
#include "CLCDBase.h"
#include "Gff4/ImageView.h"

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

// From src/Resources/0x0056AE80_Gff4_FlatFile_SetRootTemplate.cpp
// FUNCTION: 0x0056AE80
unsigned int Gff4::FlatFile::SetRootTemplate(void *tmpl)
{
    // the aligned copy is the call's temporary, destroyed after Reset
    return Reset(MakeAlignedStruct(*(Template *)tmpl));
}

// From src/Resources/0x0056B160_Gff4_FlatFile_AppendArray.cpp
// FUNCTION: 0x0056B160
unsigned int Gff4::FlatFile::AppendArray(unsigned int count, const void *data)
{
    if (count == 0)
    {
        return 0xffffffff;
    }
    unsigned int r = AppendData(4, 4, data, true, count);
    refs.insert(RefMap::value_type(r, 0x80000008));
    return r;
}

// From src/Resources/0x0056B1C0_Gff4_FlatFile_AddBlob16.cpp
// FUNCTION: 0x0056B1C0
int Gff4::FlatFile::AddBlob16(unsigned int count, void *src)
{
    if (count == 0)
    {
        return -1;
    }
    int r = AppendData(0x10, 0x10, src, true, count);
    refs.insert(RefMap::value_type(r, 0x8000000c));
    return r;
}

// From src/Resources/0x0056B220_Gff4_FlatFile_AddString.cpp
// FUNCTION: 0x0056B220
inline __declspec(noinline) int Gff4::FlatFile::AddString(void *name)
{
    wchar_t *s = *(wchar_t **)name;
    if (s == 0 || *s == L'\0')
    {
        return -1;
    }
    ECBase::ECString key(s);
    unsigned int result;
    if (strings.Contains(key))
    {
        unsigned int *v = &strings.GetOrDefault(key);
        return *v;
    }
    short *data = *(short **)name;
    unsigned int r = AppendData(2, 2, data, true, wcslen((wchar_t *)data) + 1);
    unsigned int value = r;
    refs.insert(RefMap::value_type(r, 0xE));
    strings.Insert(key, value);
    result = r;
    return result;
}

int dao_emit_FlatFile_AddString(Gff4::FlatFile *f, void *name)
{
    return f->AddString(name);
}

// From src/Resources/0x0056CE50_Gff4_FlatFile_FlatFile.cpp
// FUNCTION: 0x0056CE50
Gff4::FlatFile::~FlatFile()
{
}

// From src/Resources/0x0056F010_Gff4_FlatFile_AddSortedTemplate.cpp
// FUNCTION: 0x0056F010
int Gff4::FlatFile::AddSortedTemplate(const Template *def)
{
    return AddUniqueTemplate(templates, MakeSortedStruct(*def));
}

// From src/Resources/0x0056F0D0_Gff4_FlatFile_AddAlignedTemplate.cpp
// FUNCTION: 0x0056F0D0
int Gff4::FlatFile::AddAlignedTemplate(const Template *def)
{
    // the aligned copy is the call's temporary: its address is the returned
    // pointer, and it dies after the add
    return AddSortedTemplate(&(const Template &)MakeAlignedStruct(*def));
}

// From src/Resources/0x00580260_Gff4_FlatFile_AppendByteArray.cpp
// FUNCTION: 0x00580260
unsigned int Gff4::FlatFile::AppendByteArray(unsigned int count, const void *src)
{
    if (count == 0)
    {
        return (unsigned int)-1;
    }
    unsigned int r = AppendData(1, 1, src, true, count);
    refs.insert(RefMap::value_type(r, 0x80000000));
    return r;
}

// From src/Resources/0x0059D440_Gff4_FlatFile_AppendUIntArray.cpp
// FUNCTION: 0x0059D440
int Gff4::FlatFile::AppendUIntArray(unsigned int count, unsigned int *data)
{
    if (count == 0)
    {
        return -1;
    }
    int r = AppendData(4, 4, data, true, count);
    refs.insert(RefMap::value_type(r, 0x80000004));
    return r;
}

// From src/Resources/0x0059D4A0_Gff4_FlatFile_AppendUShortArray.cpp
// FUNCTION: 0x0059D4A0
int Gff4::FlatFile::AppendUShortArray(unsigned int count, const void *src)
{
    if (count == 0)
    {
        return -1;
    }
    int r = AppendData(2, 2, src, true, count);
    refs.insert(RefMap::value_type(r, 0x80000002));
    return r;
}

// From src/Resources/0x0059D500_Gff4_FlatFile_AppendVector4Array.cpp
// FUNCTION: 0x0059D500
int Gff4::FlatFile::AppendVector4Array(unsigned int count, const void *src)
{
    if (count == 0)
    {
        return -1;
    }
    int r = AppendData(0x10, 0x10, src, true, count);
    refs.insert(RefMap::value_type(r, 0x8000000a));
    return r;
}

namespace
{
struct StringListRegistration
{
    typedef Gff4::FlatFile::RefMap RefMap;
    RefMap::value_type entry;
    RefMap::Cursor result;

    __forceinline StringListRegistration(RefMap &refs, unsigned int offset)
        : entry(offset, 0x8000000e), result(refs.insert(entry))
    {
    }
};

typedef char StringListRegistrationStorageCheck[sizeof(StringListRegistration) >= sizeof(Gff4::FlatRef) &&
                                                        __alignof(StringListRegistration) >= __alignof(Gff4::FlatRef) &&
                                                        __has_trivial_destructor(StringListRegistration)
                                                    ? 1
                                                    : -1];

} // namespace

// FUNCTION: 0x0059DCD0
int Gff4::FlatFile::CreateStringList(unsigned int count, const ECBase::ECString *strings)
{
    if (count == 0)
        return -1;
    int offset = AppendData(4, 4, 0, true, count);
    StringListRegistration registration(refs, offset);
    if (strings)
    {
        // The insertion result is discarded. Reuse its stack storage for the list reference.
        FlatRef &ref = *::new (&registration) FlatRef;
        ref.file = this;
        ref.offset = offset;
        for (unsigned int index = 0; index < count; ++index)
            ref.SetStringElement(index, const_cast<wchar_t *>(strings[index].c_str()));
    }
    return offset;
}

// From src/Resources/0x007BAE90_Gff4_FlatFile_WriteUIntList.cpp
// FUNCTION: 0x007BAE90
unsigned int Gff4::FlatFile::WriteUIntList(unsigned int count, void *data)
{
    if (count == 0)
    {
        return (unsigned int)-1;
    }
    unsigned int r = AppendData(4, 4, data, true, count);
    refs.insert(RefMap::value_type(r, 0x80000005));
    return r;
}

// FUNCTION: 0x00A2A630
bool Gff4::FlatFile::FieldAlignmentGreater(const Field &a, const Field &b)
{
    unsigned int alignA = GetTypeAlignment(TypeWord(a.typeWord));
    unsigned int alignB = GetTypeAlignment(TypeWord(b.typeWord));
    return alignB < alignA;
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

namespace Gff4
{
void __cdecl SwapImageEndian(void *image, unsigned int size);

}

// FUNCTION: 0x00A2BA50 ECBase::ECDynArray<unsigned char>::Clear
template void ECBase::ECDynArray<unsigned char>::Clear(bool);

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
