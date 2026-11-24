#include "Gff4/FlatFile.h"

// FUNCTION: 0x0059D4A0
int Gff4::FlatFile::AppendUShortArray(unsigned int count, const void* src)
{
    if (count == 0) {
        return -1;
    }
    int r = AppendData(2, 2, src, true, count);
    refs.insert(RefMap::value_type(r, 0x80000002));
    return r;
}
