#include <intrin.h>

namespace Gff4 {
struct Field {
    int unk0;
    unsigned int typeWord;
    int dataOffset;
};
struct StructReader {
    int pad0[3];
    char* dataPtr;
    unsigned int* GetFieldTypeWord(unsigned int* out, Field* field);
};
}

// FUNCTION: 0x004D52B0
unsigned int* Gff4::StructReader::GetFieldTypeWord(unsigned int* out, Field* field)
{
    unsigned int* o = out;
    Field* f = field;
    unsigned int v = f->typeWord;
    unsigned int lo = v & 0xffff;
    if (lo == 0xffff) {
        v = *(unsigned int*)(dataPtr + f->dataOffset);
    }
    _ReadWriteBarrier();
    *o = v;
    return o;
}


