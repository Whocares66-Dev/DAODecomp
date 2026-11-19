extern "C" void* __cdecl memset(void* dst, int value, unsigned size);

namespace CBWCBlowFish {

class Block {
public:
    unsigned int x;
    unsigned int y;
    Block(unsigned int a, unsigned int b);
};

class State {
public:
    Block first;
    Block second;
    int pad10[0x48 / 4];
    int pad58[0x1000 / 4];
    State(Block b);
};

}

// FUNCTION: 0x004EF0B0
CBWCBlowFish::State::State(Block b)
    : first(0, 0), second(0, 0)
{
    memset(pad10, 0, 0x48);
    memset(pad58, 0, 0x1000);
    first = b;
    second = b;
}
