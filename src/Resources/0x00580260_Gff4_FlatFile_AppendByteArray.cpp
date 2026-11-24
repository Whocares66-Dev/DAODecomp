#include "Gff4/FlatFile.h"

// FUNCTION: 0x00580260
unsigned int Gff4::FlatFile::AppendByteArray(unsigned int count, const void* src)
{
    if (count == 0) {
        return (unsigned int)-1;
    }
    unsigned int r = AppendData(1, 1, src, true, count);
    refs.insert(RefMap::value_type(r, 0x80000000));
    return r;
}
