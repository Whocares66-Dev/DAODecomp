// Candidate for 0x0062F700 Gff4::Block::ReadTlkStringAt.

class LocString {
public:
    LocString();
};

namespace Data {
class StructAccessor {
public:
    static void* ReadFieldNameSet(void* dst, void* accessor, unsigned int offset);
};
}

namespace Gff4 {
class Block {
public:
    char pad0[0xc];
    unsigned int size;   // +0x0C
    void* ReadTlkStringAt(void* out, unsigned int offset, unsigned int fieldType);
};
}

// FUNCTION: 0x0062F700
void* Gff4::Block::ReadTlkStringAt(void* out, unsigned int offset, unsigned int fieldType)
{
    volatile unsigned int local = 0;
    if (offset + 8 <= this->size) {
        Data::StructAccessor::ReadFieldNameSet(out, this, offset);
        return out;
    }
    ((LocString*)out)->LocString::LocString();
    return out;
}
