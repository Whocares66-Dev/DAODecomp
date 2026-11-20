#include <string.h>

namespace OC3Ent { namespace Face {
class FxArchiveStoreMemoryNoCopy {
public:
    int unk00;
    unsigned int end;
    int unk08;
    void* buffer;
    unsigned int cursor;

    bool vfunction5(void* dest, unsigned int count);
};
}}

// FUNCTION: 0x00A1C430
bool OC3Ent::Face::FxArchiveStoreMemoryNoCopy::vfunction5(void* dest, unsigned int count)
{
    if (buffer != 0 && count <= end - cursor) {
        memcpy(dest, static_cast<char*>(buffer) + cursor, count);
        cursor += count;
        return true;
    }
    return false;
}
