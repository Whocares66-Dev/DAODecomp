void __cdecl _invalid_parameter_noinfo();

struct Entry {
    unsigned short offset;
    unsigned char count;
    unsigned char unk3;
};

namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* end;

    __forceinline unsigned int size() const {
        return first == 0 ? 0 : last - first;
    }

    __forceinline T& operator[](unsigned int index) {
        if (!(index < size()))
            _invalid_parameter_noinfo();
        return first[index];
    }

    void resize(unsigned int count, T value);
};
}

namespace Pathfinding {
class MapAbstractionBuilder {
public:
    int SuperBlockCount();
    int EncodeSuperEntrance(void* a1, std::vector<Entry>* table, std::vector<unsigned char>* bytes,
                            int offset, int cursor, int superBlock, int index);
    void EncodeSuperLevel(void* a1, std::vector<int>* counts, std::vector<Entry>* table,
                          std::vector<unsigned char>* bytes);
};
}

using namespace Pathfinding;

// FUNCTION: 0x00A50AC0
void MapAbstractionBuilder::EncodeSuperLevel(void* a1, std::vector<int>* counts,
                                             std::vector<Entry>* table, std::vector<unsigned char>* bytes)
{
    std::vector<Entry>* abstraction = table;
    Entry* first = table->first;
    int tableCount = first == 0 ? 0 : table->last - first;
    int cursor;
    static_cast<volatile int&>(cursor) = bytes->size();
    MapAbstractionBuilder* self = this;

    unsigned int oldSize = first == 0 ? 0 : table->last - first;
    table->resize(self->SuperBlockCount() + oldSize, Entry());
    counts->resize(self->SuperBlockCount(), 0);

    for (unsigned int block = 0; (int)block < self->SuperBlockCount(); ++block) {
        int start = cursor;
        int count = (*counts)[block];
        cursor += count * 2;
        (*abstraction)[block + tableCount].offset = (unsigned short)start;
        (*abstraction)[block + tableCount].count = (unsigned char)(*counts)[block];

        int pos = start;
        for (int i = 0; i < (*counts)[block]; ++i, pos += 2) {
            cursor += self->EncodeSuperEntrance(a1, abstraction, bytes, pos, cursor, block, i);
        }
    }
}
