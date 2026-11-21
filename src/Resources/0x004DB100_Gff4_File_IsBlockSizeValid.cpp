#include <map>
#include "Gff4/TypeWord.h"

template<class K, class V>
class Map {
public:
    typedef std::map<K, V> Tree;
    Tree tree;
    int unkC;
    V fallback;

    struct Iterator {
        typename Tree::const_iterator it;
        bool valid;

        Iterator() {}
    };

    __forceinline Iterator Begin() {
        bool nonempty = tree.size() != 0;
        Iterator first;
        if (nonempty) {
            first.it = tree.begin();
            first.valid = true;
        } else {
            first.valid = false;
        }
        return first;
    }
};

namespace Gff4 {
class File;

class Block {
public:
    File* file;
    unsigned typeWord;
    void* data;
    unsigned size;
    void* buffer;
    Map<unsigned, Block*>* children;

    unsigned ReadUint32Checked(unsigned offset, TypeWord typeWord);
};

class File {
public:
    unsigned GetTypeSizeFwd(TypeWord typeWord);
    unsigned GetTypeAlignmentFwd(TypeWord typeWord);
    bool IsBlockSizeValid(Block* block);
};
}

// FUNCTION: 0x004DB100
bool Gff4::File::IsBlockSizeValid(Block* block) {
    unsigned typeWord = block->typeWord;
    unsigned expectedSize;
    if (typeWord == 14) {
        expectedSize = block->ReadUint32Checked(0, TypeWord(4)) * 2 + 4;
        GetTypeAlignmentFwd(TypeWord(typeWord));
    } else if (static_cast<unsigned char>(typeWord >> 31) & 1) {
        typeWord &= 0x7fffffff;
        unsigned count = block->ReadUint32Checked(0, TypeWord(4));
        expectedSize = GetTypeSizeFwd(TypeWord(typeWord)) * count + 4;
        GetTypeAlignmentFwd(TypeWord(typeWord));
    } else {
        expectedSize = GetTypeSizeFwd(TypeWord(typeWord));
        GetTypeAlignmentFwd(TypeWord(typeWord));
    }

    if (expectedSize != block->size)
        return false;

    Map<unsigned, Block*>* children = block->children;
    if (children) {
        Map<unsigned, Block*>::Iterator cursor = children->Begin();
        if (cursor.valid) {
            for (;;) {
                bool valid = cursor.valid;
                Block* const* value;
                if (valid)
                    value = &cursor.it->second;
                else
                    value = &children->fallback;

                Block* child = *value;
                if (child && !IsBlockSizeValid(child))
                    return false;

                Map<unsigned, Block*>::Tree* tree = &children->tree;
                if (!cursor.valid)
                    break;
                ++cursor.it;
                if (cursor.it == tree->end() || !cursor.valid)
                    break;
            }
        }
    }
    return true;
}

