#include "Gff4/FlatFile.h"

// FUNCTION: 0x00A2BE90
int Gff4::FlatFile::AddDwordArray(unsigned int typeId, unsigned int count, void* data)
{
    if (count == 0) {
        return -1;
    }
    unsigned int r = AppendData(4, 4, data, true, count);
    refs.insert(RefMap::value_type(r, typeId | 0xe0000000));
    return r;
}
