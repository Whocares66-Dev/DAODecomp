#include "VC8VectorAccess.h"
#include <vector>
#include "Pathfinding/MapAbstractionBuilder.h"
void __cdecl _invalid_parameter_noinfo();

struct Entry {
    unsigned short offset;
    unsigned char count;
    unsigned char unk3;
};





using namespace Pathfinding;

// FUNCTION: 0x00A50AC0
void MapAbstractionBuilder::EncodeSuperLevel(void* a1, std::vector<int>* counts, std::vector<Entry>* table, std::vector<unsigned char>* bytes)
{
    std::vector<Entry>* abstraction = table;
    Entry* first = VC8VectorFirst(*(table));
    int tableCount = first == 0 ? 0 : VC8VectorLast(*(table)) - first;
    int cursor;
    static_cast<volatile int&>(cursor) = bytes->size();
    MapAbstractionBuilder* self = this;

    unsigned int oldSize = first == 0 ? 0 : VC8VectorLast(*(table)) - first;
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
            cursor += self->EncodeSuperEntrance((Pathfinding::MapAbstraction *)(a1), abstraction, bytes, pos, cursor, block, i);
        }
    }
}
