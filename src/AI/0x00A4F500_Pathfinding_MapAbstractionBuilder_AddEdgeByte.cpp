#include "VC8VectorAccess.h"
#include <vector>


namespace Pathfinding {
class MapAbstractionBuilder {
public:
    char pad0[0x30];
    int unk30;
    unsigned char EncodeEdgeByte(int a4, int a6, int a7);
    void WriteByte(unsigned int index, unsigned char value, void* bytes);
    int AddEdgeByte(void* bytes, int start, int count, int a4, int a5, int a6, int a7);
};
}

void __cdecl _invalid_parameter_noinfo();

using namespace Pathfinding;

// FUNCTION: 0x00A4F500
int MapAbstractionBuilder::AddEdgeByte(void* bytes, int start, int count, int a4, int a5, int a6, int a7)
{
    std::vector<unsigned char>* vec = (std::vector<unsigned char>*)bytes;
    unsigned char enc = EncodeEdgeByte(a4, a6, a7);
    int index = start + count;
    if (start < index) {
        do {
            unsigned int size = VC8VectorFirst(*(vec)) == 0 ? 0 : (unsigned int)((char*)VC8VectorLast(*(vec)) - (char*)VC8VectorFirst(*(vec)));
            if (!((unsigned int)start < size)) {
                _invalid_parameter_noinfo();
            }
            if ((int)VC8VectorFirst(*(vec))[start] == (int)(signed char)enc) {
                return 0;
            }
            start = start + 1;
        } while (start < index);
    }
    vec->resize(index + 1, 0);
    WriteByte(index, enc, bytes);
    return 1;
}
