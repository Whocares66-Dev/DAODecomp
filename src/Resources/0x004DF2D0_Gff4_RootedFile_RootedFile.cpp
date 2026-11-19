// Candidate for 0x004DF2D0 Gff4::RootedFile::RootedFile.

namespace Gff4 {
class Block;

class File {
public:
    File();
    int unk0[11];
};

class RootedFile : public File {
public:
    RootedFile();
    File* pendingTemplates;
    Block* rootBlock;
};
}

using namespace Gff4;

// FUNCTION: 0x004DF2D0
Gff4::RootedFile::RootedFile()
{
    pendingTemplates = 0;
    rootBlock = 0;
}
