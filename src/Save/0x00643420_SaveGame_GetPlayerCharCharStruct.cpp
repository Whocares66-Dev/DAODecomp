namespace Gff4 { struct BlockRef; }
// GetRootRef is supplied by File; augment the verified header's declarations.
#define File() File(); BlockRef GetRootRef()
#include "Gff4/RootedFile.h"  // verified class header (tools/adopt.py)
#undef File
namespace Gff4 {
class Block;
struct BlockRef {
    Block* block;
    unsigned int unk4;
    unsigned int offset;
    BlockRef() {}
    BlockRef(Block* block_, unsigned int unk4_, unsigned int offset_) : block(block_), unk4(unk4_), offset(offset_) {}
    BlockRef GetStructField(unsigned int id);
    BlockRef GetReferenceField(unsigned int id);
    bool IsReferenceNull();
    BlockRef ResolveReference();
};
}

class SaveGame {
public:
    Gff4::BlockRef GetPlayerCharCharStruct();
    int pad0[4];
    Gff4::RootedFile* saveFile;
    Gff4::RootedFile* metaFile;
};

// FUNCTION: 0x00643420
Gff4::BlockRef SaveGame::GetPlayerCharCharStruct()
{
    if (saveFile != 0) {
        Gff4::BlockRef root = saveFile->GetRootRef();
        if (root.block != 0) {
            Gff4::BlockRef r = root.GetStructField(0x3e82);
            if (r.block != 0) {
                Gff4::BlockRef ref = r.GetReferenceField(0x3f50);
                Gff4::BlockRef h;
                if (ref.block != 0) {
                    if (ref.IsReferenceNull()) {
                        goto fail;
                    }
                    h = ref.ResolveReference();
                } else {
                    h = r.GetStructField(0x3f50);
                }
                if (h.block == 0) {
                    goto fail;
                }
                return h;
            }
        }
    }
fail:
    return Gff4::BlockRef(0,0,0);
}
