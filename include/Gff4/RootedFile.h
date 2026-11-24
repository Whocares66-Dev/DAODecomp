#pragma once
#ifdef TypeWord
// Preserve the alias supplied by legacy includers.
#pragma push_macro("TypeWord")
#undef TypeWord
#include "Gff4/TypeWord.h"
namespace Gff4 { typedef TypeWord RootedFileWord; }
#pragma pop_macro("TypeWord")
namespace Gff4 { typedef RootedFileWord TypeWord; }
#else
#include "Gff4/TypeWord.h"
#endif

#include "Gff4/File.h"
#include "Gff4/Block.h"

namespace Gff4 {
class RootedFile : public File {
public:
    RootedFile();
    ~RootedFile();
    int DefineRootTemplate(void* templateByValue);
    bool CommitRootBlock();
    int AddTemplate(void* templateByValue);
    void Reset();
    bool Load(const void* volatile image, unsigned int size);
    File* pendingTemplates;
    Block* rootBlock;
    __forceinline Block*& TakeRoot(Block** o) {
        *o = 0;
        return rootBlock;
    }
};
}
