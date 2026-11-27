#include "ECFileAccess/PNGFileAccess.h"
#include <string.h>

extern unsigned char DAT_00AF0460;
extern unsigned char DAT_00AF0461;
extern unsigned char DAT_00B58CE4[];

// FUNCTION: 0x00A39A80
bool ECFileAccess::PNGFileAccess::FindTextChunk(const ECBase::ECString& keyword, unsigned int* outOffset)
{
    unsigned char chunk[8];
    unsigned int startPos = Tell();
    Seek(DAT_00AF0460, 0, 0);
    Read(chunk, 8, 1);
    if (memcmp(DAT_00B58CE4, chunk, 8) == 0 && Read(chunk, 4, 2) > 0) {
        unsigned char tag[4] = {'t', 'E', 'X', 't'};
        do {
            unsigned int size = ((chunk[0] * 256u + chunk[1]) * 256u + chunk[2]) * 256u + chunk[3];
            if (memcmp(chunk + 4, tag, 4) == 0) {
                unsigned char* data = static_cast<unsigned char*>(::operator new(size));
                Read(data, size, 1);
                if (memcmp(data, keyword.ToNarrow().c_str(), keyword.size()) == 0 && data[keyword.size()] == 0) {
                    *outOffset = Tell() + (-8 - size);
                    ::operator delete(data);
                    Seek(DAT_00AF0460, startPos, 0);
                    return true;
                }
                ::operator delete(data);
                Seek(DAT_00AF0461, 4, 0);
            } else {
                Seek(DAT_00AF0461, size + 4, 0);
            }
        } while (Read(chunk, 4, 2) > 0);
    }
    *outOffset = Size();
    Seek(DAT_00AF0460, startPos, 0);
    return false;
}
