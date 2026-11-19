namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    void resize(unsigned int n, T value);
};
}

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
            unsigned int size = vec->first == 0 ? 0 : (unsigned int)((char*)vec->last - (char*)vec->first);
            if (!((unsigned int)start < size)) {
                _invalid_parameter_noinfo();
            }
            if ((int)vec->first[start] == (int)(signed char)enc) {
                return 0;
            }
            start = start + 1;
        } while (start < index);
    }
    vec->resize(index + 1, 0);
    WriteByte(index, enc, bytes);
    return 1;
}
