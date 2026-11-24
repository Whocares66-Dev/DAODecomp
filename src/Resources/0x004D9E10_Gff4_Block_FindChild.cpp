template<class K, class V> struct Map {
    V* TryFind(void* out, const K* key);
};

struct MapNode {
    int first;
    int second;
    unsigned char flag;
};

namespace Gff4 {
class Block {
public:
    char pad0[0x14];
    Map<unsigned int, int>* children;
    bool FindChild(unsigned int offset, Block** child);
};
}

void __cdecl _invalid_parameter_noinfo();

// FUNCTION: 0x004D9E10
bool Gff4::Block::FindChild(unsigned int offset, Block** child)
{
    Block* result = 0;
    if (this->children != 0) {
        unsigned int local[3];
        MapNode* p = (MapNode*)this->children->TryFind(local, &offset);
        int a = p->first;
        int b = p->second;
        if (p->flag != 0) {
            if (a == 0) {
                _invalid_parameter_noinfo();
            }
            if (b == *(int*)(a + 4)) {
                _invalid_parameter_noinfo();
            }
            result = *(Block**)(b + 0x10);
        }
    }
    *child = result;
    return result != 0;
}
