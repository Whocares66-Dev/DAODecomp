#include <intrin.h>

namespace Gff4 {
struct FieldRef {
    int unk0;
    unsigned short index;
    unsigned short unk6;
    int offset;
};
struct StructReader {
    int pad0[3];
    char* dataPtr;
    unsigned int GetFieldRawDword(FieldRef* field);
};
}

// FUNCTION: 0x004D52E0
unsigned int Gff4::StructReader::GetFieldRawDword(FieldRef* field)
{
    unsigned int idx = field->index;
    _ReadWriteBarrier();
    if (idx == 0xffff) {
        return *(unsigned int*)(dataPtr + field->offset + 4);
    }
    return *(unsigned int*)(dataPtr + field->offset);
}
