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
