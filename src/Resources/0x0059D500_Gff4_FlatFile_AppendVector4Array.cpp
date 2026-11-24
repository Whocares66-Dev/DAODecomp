#include "Gff4/FlatFile.h"

// FUNCTION: 0x0059D500
int Gff4::FlatFile::AppendVector4Array(unsigned int count, const void* src)
{
    if (count == 0) {
        return -1;
    }
    int r = AppendData(0x10, 0x10, src, true, count);
    refs.insert(RefMap::value_type(r, 0x8000000a));
    return r;
}
