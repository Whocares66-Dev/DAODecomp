#pragma once

#include "Gff4/TypeWord.h"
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
    int DefineRootTemplate(const Template *value);
    bool CommitRootBlock();
    int AddTemplate(const Template *value);
    void Reset();
    bool Load(const void *volatile image, unsigned int size);
    bool Write(ECBase::ECDynArray<unsigned char> &output); // 0x004DBF40
    // both read rootBlock (+0x30), past File's 0x2C bytes (addr-lib 5155, 5175)
    BlockRef GetRootRef();   // 0x004DAAA0: {rootBlock, 0, the root template's label}, ret 4
    bool IsRootBlockValid(); // 0x004DB5B0: IsBlockSizeValid(rootBlock)
    File *pendingTemplates;
    Block *rootBlock;
    Block *&TakeRoot(Block **o)
    {
        *o = 0;
        return rootBlock;
    }
};
} // namespace Gff4
