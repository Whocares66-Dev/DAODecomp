#include "Gff4/File.h"
#include "Map.h"

extern unsigned int DAT_00AF0F9C;

// FUNCTION: 0x004DAF10
bool Gff4::File::AssignBlockOffsets(Block* block, unsigned int* outStart, unsigned int* outEnd)
{
    {
        unsigned int base = *outEnd;
        unsigned int typeWord = block->typeWord;
        unsigned int count = 0;
        if (typeWord == 14 || (static_cast<unsigned char>(typeWord >> 31) & 1)) {
            count = block->ReadUint32Checked(0, TypeWord(4));
        }

        unsigned int size = 0;
        unsigned int padding = 0;
        unsigned int alignment;
        GetTypeLayout(this, TypeWord(typeWord), count, base, &size, &padding, &alignment);
        *outStart = base + padding;
        *outEnd = *outStart + size;
    }

    Map<unsigned int, Block*>* children = reinterpret_cast<Map<unsigned int, Block*>*>(block->children);
    if (children) {
        Map<unsigned int, Block*>::Iterator cursor = children->Begin();
        while (cursor.valid) {
            unsigned int field = children->Key(cursor);
            Block* child = children->Value(cursor);

            if (child) {
                unsigned int childOffset = 0;
                if (!AssignBlockOffsets(child, &childOffset, outEnd)) {
                    return false;
                }
                block->WriteUint32(field, &childOffset);
            } else {
                block->WriteUint32(field, &DAT_00AF0F9C);
            }

            if (!cursor.valid) {
                break;
            }
            ++cursor.it;
            if (cursor.it == children->entries.end()) {
                break;
            }
        }
    }
    return true;
}
