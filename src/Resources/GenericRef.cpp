#include <string>
#include "ECBase/ECString.h"
#include "Gff4/Block.h"
#include "Gff4/File.h"
#include "Gff4/GenericRef.h"
#include "StringTable.h"
#include <wchar.h>
#include "VC8StringOperations.h"

// FUNCTION: 0x004D53E0
unsigned int *Gff4::GenericRef::GetStructReader(unsigned int *out)
{
    int size = a;
    if (size != -1)
    {
        const FileHeader *header = (const FileHeader *)block;
        unsigned int lo = imageSize;
        out[2] = typeIndex;
        unsigned int end = (unsigned int)(header->dataOffset + size);
        out[1] = lo;
        end += (unsigned int)header;
        out[0] = (unsigned int)header;
        out[3] = end;
        lo += (unsigned int)header;
        if ((end > lo) || (end <= (unsigned int)header))
        {
            volatile unsigned int *v = out;
            v[3] = 0;
            v[1] = 0;
            v[0] = 0;
        }
    }
    else
    {
        volatile unsigned int *v = out;
        v[2] = 0;
        v[3] = 0;
        v[1] = 0;
        v[0] = 0;
    }
    return out;
}

namespace Gff4
{
static __forceinline Block *NewWideStringBlock(File *file, unsigned int count, const wchar_t *text)
{
    return file->NewBlockFwd(14, count, const_cast<wchar_t *>(text));
}
} // namespace Gff4
