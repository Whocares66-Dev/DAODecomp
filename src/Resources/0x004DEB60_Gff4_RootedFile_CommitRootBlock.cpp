namespace std {
template<class T> struct vector {
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    int _Pad;
    vector(const vector& other);
    vector& operator=(const vector& other);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

void operator_delete(void* p);

namespace Gff4 {
class Template;
class Block;

struct Words7 {
    int v[7];
};

struct TypeWord {
    unsigned v;
    TypeWord(unsigned x) : v(x) {}
    TypeWord(const TypeWord& o) : v(o.v) {}
};

class File {
public:
    Words7 head;
    std::vector<Template> templates;
    bool ConvertToType(Block* block, File* ctx, TypeWord typeWord, File* pending, Block** out);
    Block* NewBlock(File* ctx, TypeWord typeWord, void* data, unsigned size);
};

class RootedFile : public File {
public:
    bool CommitRootBlock();
    File* pendingTemplates;
    Block* rootBlock;
    __forceinline Block*& TakeRoot(Block** o)
    {
        *o = 0;
        return rootBlock;
    }
};
}

using namespace Gff4;

// FUNCTION: 0x004DEB60
bool Gff4::RootedFile::CommitRootBlock()
{
    File* pending = pendingTemplates;
    if (pending != 0) {
        if (rootBlock != 0) {
            Block* out;
            bool ok = ConvertToType(TakeRoot(&out), this, 0x40000000, pending, &out);
            rootBlock = out;
            pending = pendingTemplates;
            *(Words7*)&head = *(Words7*)&pending->head;
            templates = pending->templates;
            File* p = pendingTemplates;
            if (p != 0) {
                p->templates.~vector();
                operator_delete(p);
            }
            pendingTemplates = 0;
            return ok;
        }
        *(Words7*)&head = *(Words7*)&pending->head;
        templates = pending->templates;
        File* p = pendingTemplates;
        if (p != 0) {
            p->templates.~vector();
            operator_delete(p);
        }
        pendingTemplates = 0;
        rootBlock = NewBlock(this, 0x40000000, 0, 0);
        return true;
    }
    return false;
}
