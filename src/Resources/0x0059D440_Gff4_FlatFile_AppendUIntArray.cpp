#include "Gff4/FlatFile.h"

// FUNCTION: 0x0059D440
int Gff4::FlatFile::AppendUIntArray(unsigned int count, unsigned int* data)
{
    if (count == 0) {
        return -1;
    }
    int r = AppendData(4, 4, data, true, count);
    refs.insert(RefMap::value_type(r, 0x80000004));
    return r;
}
