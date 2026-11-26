#include "EC/CExteriorChunk.h"
#include "EC/ChunkTile.h"

// FUNCTION: 0x005CCEE0
int EC::CExteriorChunk::GetState()
{
    for (unsigned int i = 0; i < chunks.InlineSize(); ++i) {
        if (chunks[i]->unk2BC == 0) {
            return 7;
        }
    }
    return 6;
}
