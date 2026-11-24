#include <wchar.h>
#include "Gff4/FlatFile.h"

// FUNCTION: 0x0056B220
int Gff4::FlatFile::AddString(void* name)
{
    wchar_t* s = *(wchar_t**)name;
    if (s == 0 || *s == L'\0') {
        return -1;
    }
    ECBase::ECString key(s);
    unsigned int result;
    if (strings.Contains(key)) {
        unsigned int* v = &strings.GetOrDefault(key);
        return *v;
    }
    short* data = *(short**)name;
    unsigned int r = AppendData(2, 2, data, true, wcslen((wchar_t*)data) + 1);
    unsigned int value = r;
    refs.insert(RefMap::value_type(r, 0xE));
    strings.Insert(key, value);
    result = r;
    return result;
}
