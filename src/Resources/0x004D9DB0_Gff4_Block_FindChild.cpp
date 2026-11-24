void __cdecl _invalid_parameter_noinfo();

template<class K, class V>
class Map {
public:
    struct Result {
        volatile int node;
        volatile int entry;
        bool found;
    };
    void TryFind(Result* out, const K* key);
};

namespace Gff4 {
class Block {
public:
    char pad0[0xc];
    unsigned int size;   // +0x0C
    void* buffer;        // +0x10
    Map<unsigned int, int>* children;   // +0x14
    bool FindChild(unsigned int offset, Block** child);
};
}

// FUNCTION: 0x004D9DB0
bool Gff4::Block::FindChild(unsigned int offset, Block** child)
{
    Block* result = 0;
    if (this->children != 0) {
        Map<unsigned int, int>::Result r;
        this->children->TryFind(&r, &offset);
        if (r.found) {
            int* node = (int*)r.node;
            if (node == 0) {
                _invalid_parameter_noinfo();
            }
            int entry = r.entry;
            if (entry == node[1]) {
                _invalid_parameter_noinfo();
            }
            result = *(Block**)(entry + 0x10);
        }
    }
    *child = result;
    return result != 0;
}

