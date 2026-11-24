#include "Gff4/FlatFile.h"

// FUNCTION: 0x00A2BEF0
int Gff4::FlatFile::AddCountedBlock(int count, const void* data)
{
    if (count == 0)
        return -1;
    unsigned int r = AppendData(8, 4, data, true, count);
    refs.insert(RefMap::value_type(r, 0xa000ffff));
    return r;
}
