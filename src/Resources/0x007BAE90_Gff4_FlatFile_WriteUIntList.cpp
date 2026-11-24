#include "Gff4/FlatFile.h"

// FUNCTION: 0x007BAE90
unsigned int Gff4::FlatFile::WriteUIntList(unsigned int count, void* data)
{
    if (count == 0) {
        return (unsigned int)-1;
    }
    unsigned int r = AppendData(4, 4, data, true, count);
    refs.insert(RefMap::value_type(r, 0x80000005));
    return r;
}
