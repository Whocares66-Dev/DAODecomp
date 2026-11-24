#include "Gff4/FlatFile.h"

// FUNCTION: 0x0056B160
unsigned int Gff4::FlatFile::AppendArray(unsigned int count, const void* data)
{
    if (count == 0) {
        return 0xffffffff;
    }
    unsigned int r = AppendData(4, 4, data, true, count);
    refs.insert(RefMap::value_type(r, 0x80000008));
    return r;
}
