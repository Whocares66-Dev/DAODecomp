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

int dao_emit_FlatFile_AddString(Gff4::FlatFile *f, void *name)
{
    return f->AddString(name);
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
