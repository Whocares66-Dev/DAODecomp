// best attempt, score 4 (0 = match), Claude Haiku 5.5: score 4: all 78 function bytes match (0 bytes differ); only the compiler-generated __ehhandler$??1RootedFile@Gff4@@QAE@XZ at 0x00a7ba0d differs (10 bytes). Model: File{int unk0[7]}; RootedFile : File { std::vector<Template> templates (at +0x1c, stand-in with _Tidy() throw() and ~vector(){_Tidy();}, 3 pointers + int pad = 16 bytes); int unk28; pendingTemplates; rootBlock }; ~RootedFile(){ Reset(); }. Without throw() on _Tidy the code grows (86 bytes), so throw() is needed. Suspect the ehhandler difference comes from the member layout/type of the vector (its unwind action), not the function code. Checks used: 3.
// Candidate for 0x004DF490 Gff4::RootedFile::~RootedFile.

namespace std {
template<class T> struct vector {
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    int _Pad;
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace Gff4 {
class Block;
class Template;

class File {
public:
    int unk0[7];
};

class RootedFile : public File {
public:
    ~RootedFile();
    void Reset();
    std::vector<Template> templates;
    int unk28;
    File* pendingTemplates;
    Block* rootBlock;
};
}

using namespace Gff4;

// FUNCTION: 0x004DF490
Gff4::RootedFile::~RootedFile()
{
    Reset();
}
