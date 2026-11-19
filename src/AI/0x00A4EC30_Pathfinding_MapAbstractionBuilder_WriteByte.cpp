void __cdecl _invalid_parameter_noinfo();

struct ByteVec {
    int unk0;
    unsigned char* first;
    unsigned char* last;
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    unsigned char& operator[](unsigned int i) {
        if (i >= size())
            _invalid_parameter_noinfo();
        return *(first + i);
    }
};

namespace Pathfinding {
class MapAbstractionBuilder {
public:
    static void __stdcall WriteByte(unsigned int index, unsigned char value, void* bytes);
};
}

// FUNCTION: 0x00A4EC30
void __stdcall Pathfinding::MapAbstractionBuilder::WriteByte(unsigned int index, unsigned char value, void* bytes)
{
    (*(ByteVec*)bytes)[index] = value;
}
