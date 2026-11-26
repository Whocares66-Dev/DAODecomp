#include "CBWCBlowFish/Block.h"
#include "Gff4/Block.h"
#include "Map.h"

extern const unsigned int DAT_00AF0F9C;

// From src/Resources/0x004EF090_CBWCBlowFish_Block_Block.cpp

// FUNCTION: 0x004EF090
CBWCBlowFish::Block::Block(unsigned int a, unsigned int b)
{
    this->a = a;
    this->b = b;
}

// From src/Resources/0x004DC680_Gff4_Block_RemoveChild.cpp
// FUNCTION: 0x004DC680
bool Gff4::Block::RemoveChild(unsigned int offset)
{
    typedef Map<unsigned int, Block*> ChildMap;
    if (this->children != 0) {
        ChildMap::Tree::iterator it;
        bool found = false;
        {
            ChildMap::Iterator result = static_cast<ChildMap*>(this->children)->TryFind(offset);
            if (result.valid) {
                it = result.it;
                found = true;
            }
        }
        if (found) {
            Block* child = it->second;
            if (child != 0) {
                child->Clear();
                delete child;
            }
            static_cast<ChildMap*>(this->children)->entries.erase(it);
        }
        if (static_cast<ChildMap*>(this->children)->entries.size() == 0) {
            delete static_cast<ChildMap*>(this->children);
            this->children = 0;
        }
    }
    WriteUint32(offset, &DAT_00AF0F9C);
    return true;
}
