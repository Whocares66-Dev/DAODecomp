#include "Gff4/TypeWord.h"
#include <map>

template<class K, class V>
class Map {
public:
    typedef std::map<K, V> Tree;

    Tree tree;
    K defaultKey;
    V defaultValue;

    struct Iterator {
        typename Tree::iterator it;
        bool valid;
        Iterator() {}
    };

    __forceinline Iterator Begin() {
        bool nonempty = !tree.empty();
        Iterator i;
        if (nonempty) {
            i.it = tree.begin();
            i.valid = true;
        } else {
            i.valid = false;
        }
        return i;
    }

    __forceinline const K& Key(Iterator i) const {
        return i.valid ? i.it->first : defaultKey;
    }

    __forceinline void Next(Iterator& i) {
        if (i.valid) {
            ++i.it;
            if (i.it == tree.end())
                i.valid = false;
        }
    }
};

namespace Gff4 {
class File {
public:
    unsigned int GetTypeSizeFwd(TypeWord typeWord);
};

class Block {
public:
    typedef Map<unsigned int, Block*> Children;

    File* file;
    unsigned int typeWord;
    unsigned char* data;
    unsigned int size;
    void* buffer;
    Children* children;

    bool IsUnset(unsigned int offset, TypeWord typeWord);
};
}

// FUNCTION: 0x004DACD0
bool Gff4::Block::IsUnset(unsigned int offset, TypeWord typeWord)
{
    unsigned int length = file->GetTypeSizeFwd(typeWord);
    if (data) {
        unsigned char* p = data + offset;
        for (unsigned int i = 0; i < length; ++i, ++p) {
            if (*p != 0xff)
                return false;
        }
    }

    Children* owner = children;
    if (owner) {
        Children::Iterator i = owner->Begin();
        for (; i.valid; children->Next(i)) {
            unsigned int key = children->Key(i);
            if (key >= offset && key < offset + length)
                return false;
        }
    }
    return true;
}
