#pragma once
#ifdef TypeWord
// Preserve the alias supplied by legacy includers.
#pragma push_macro("TypeWord")
#undef TypeWord
#include "Gff4/TypeWord.h"
namespace Gff4
{
typedef TypeWord RootedFileWord;
}
#pragma pop_macro("TypeWord")
namespace Gff4
{
typedef RootedFileWord TypeWord;
}
#else
#include "Gff4/TypeWord.h"
#endif

#include "Gff4/File.h"
#include "Gff4/Block.h"

namespace Gff4
{
class BlockRef;
class RootedFile : public File
{
  public:
    RootedFile();
    ~RootedFile();
    int DefineRootTemplate(void *templateByValue);
    bool CommitRootBlock();
    int AddTemplate(void *templateByValue);
    void Reset();
    bool Load(const void *volatile image, unsigned int size);
    bool FUN_004DBF40(ECBase::ECDynArray<unsigned char> &output); // 0x004DBF40
    // both read rootBlock (+0x30), past File's 0x2C bytes (addr-lib 5155, 5175)
    BlockRef GetRootRef();   // 0x004DAAA0: {rootBlock, 0, the root template's label}, ret 4
    bool IsRootBlockValid(); // 0x004DB5B0: IsBlockSizeValid(rootBlock)
    File *pendingTemplates;
    Block *rootBlock;
    __forceinline Block *&TakeRoot(Block **o)
    {
        *o = 0;
        return rootBlock;
    }
};
} // namespace Gff4
