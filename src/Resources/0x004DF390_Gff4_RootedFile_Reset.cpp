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

namespace ECMemory {
void operator_delete(void* p);
}

namespace Gff4 {
class Block {
public:
    void Clear();
};

class Template;

class File {
public:
    void Reset();
    int unk0[7];
    std::vector<Template> templates;
};

class RootedFile : public File {
public:
    void Reset();
    File* pendingTemplates;
    Block* rootBlock;
};
}

using namespace Gff4;

// FUNCTION: 0x004DF390
void Gff4::RootedFile::Reset()
{
    File::Reset();
    File* p = pendingTemplates;
    if (p != 0) {
        p->templates.~vector();
        ECMemory::operator_delete(p);
    }
    Block* b = rootBlock;
    pendingTemplates = 0;
    if (b != 0) {
        b->Clear();
        ECMemory::operator_delete(b);
    }
    rootBlock = 0;
}
