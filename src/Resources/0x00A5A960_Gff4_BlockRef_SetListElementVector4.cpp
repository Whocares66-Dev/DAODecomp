#include "Gff4/BlockRef.h"
#include "Gff4/TypeWord.h"  // verified class header (tools/adopt.py)
#include "Gff4/Block.h"
#include "Gff4/File.h"
namespace Gff4 {

class Block;






}

// FUNCTION: 0x00A5A960
void Gff4::BlockRef::SetListElementVector4(unsigned int index, const void* vec4)
{
    Gff4::Block* child = 0;
    if (block->FindChild(unk4, &child)) {
        Gff4::TypeWord tw(offset);
        unsigned int size = block->file->GetTypeSizeFwd(tw);
        child->WriteVector4At(size * index + 4, (float*)vec4);
    }
}
