#pragma once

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

namespace Gff4 {
class Template;
class Block {
public:
    void Clear();
};
struct Words7 { int v[7]; };
struct TypeWord {
    unsigned v;
    TypeWord(unsigned x) : v(x) {}
    TypeWord(const TypeWord& o) : v(o.v) {}
};
class File {
public:
    File();
    Words7 head;
    std::vector<Template> templates;
    int DefineRootTemplate(void* templateByValue);
    int AddTemplate(void* templateByValue);
    void Reset();
    bool ConvertToType(Block* block, File* ctx, TypeWord typeWord, File* pending, Block** out);
    Block* NewBlock(File* ctx, TypeWord typeWord, void* data, unsigned size);
    bool ReadTemplates(const void* data, unsigned int size);
    bool ReadBlockFromImage(const void* data, unsigned int size, unsigned int zero, TypeWord id, Block** out);
};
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
