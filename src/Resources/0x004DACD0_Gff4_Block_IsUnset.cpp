#include "Gff4/TypeWord.h"
#include <map>
#include "Map.h"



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
