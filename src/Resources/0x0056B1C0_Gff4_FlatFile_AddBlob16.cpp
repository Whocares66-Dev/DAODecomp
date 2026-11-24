#include "Gff4/FlatFile.h"

// FUNCTION: 0x0056B1C0
int Gff4::FlatFile::AddBlob16(unsigned int count, void* src)
{
    if (count == 0) {
        return -1;
    }
    int r = AppendData(0x10, 0x10, src, true, count);
    refs.insert(RefMap::value_type(r, 0x8000000c));
    return r;
}
