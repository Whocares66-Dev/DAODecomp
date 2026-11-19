// Candidate for 0x004EF090 CBWCBlowFish::Block::Block. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace CBWCBlowFish {
class Block {
public:
    unsigned int a;
    unsigned int b;
    Block(unsigned int a, unsigned int b);
};
}

// FUNCTION: 0x004EF090
CBWCBlowFish::Block::Block(unsigned int a, unsigned int b)
{
    this->a = a;
    this->b = b;
}
