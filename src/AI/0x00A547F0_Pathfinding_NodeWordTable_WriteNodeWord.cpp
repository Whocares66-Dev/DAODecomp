#include <string.h>
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> struct vector {
    int proxy; T* first; T* last; T* end;
    vector() : first(0), last(0), end(0) {}
    vector(const vector&) : first(0), last(0), end(0) {}
    ~vector() {}
    unsigned size() const { return first == 0 ? 0 : last-first; }
    T& operator[](unsigned i) { if (i >= size()) _invalid_parameter_noinfo(); return first[i]; }
    void resize(unsigned, T = T());
};
template<class K, class V> struct map {
    struct node { node* left; node* parent; node* right; int flags; V value; };
    struct iterator {
        map* owner; node* ptr;
        iterator(map* o, node* p) : owner(o), ptr(p) {}
        iterator(const iterator& r) : owner(r.owner), ptr(r.ptr) {}
        bool operator!=(const iterator& r) const {
            if (!owner || owner != r.owner) _invalid_parameter_noinfo();
            return ptr != r.ptr;
        }
        node* operator->() const {
            if (!owner) _invalid_parameter_noinfo();
            if (ptr == owner->head) _invalid_parameter_noinfo();
            return ptr;
        }
    };
    int proxy; node* head; int count;
    node* _Lbound(const K&);
    iterator end() { return iterator(this, head); }
    __declspec(noinline) iterator find(const K& key) {
        node* p = _Lbound(key);
        return iterator(this, p == head || key < (K)p->flags ? head : p);
    }
    V& operator[](const K&);
};
}
namespace Pathfinding {
class NodeWordTable {
public:
    std::map<unsigned, int> words;
    std::vector<std::vector<unsigned> > blocks;
    unsigned gridWidthWords;
    int unk20;
    int BlockIndex(unsigned);
    int CellInBlock(unsigned);
    void WriteNodeWord(unsigned, unsigned*);
};
}
__declspec(noinline) int Pathfinding::NodeWordTable::BlockIndex(unsigned node)
{ return (int)(((node >> 4) & 0xfff) * gridWidthWords + (node >> 0x14)); }
// FUNCTION: 0x00A547F0
void Pathfinding::NodeWordTable::WriteNodeWord(unsigned node, unsigned* value)
{
    unsigned v;
    std::map<unsigned, int>::iterator it = words.find(BlockIndex(node));
    if (it != words.end()) {
        v = *value;
        blocks[it->value][CellInBlock(node)] = v;
        return;
    }
    if (unk20 < blocks.size()) {
        ++unk20;
        words[BlockIndex(node)] = unk20 - 1;
        unsigned v = *value;
        blocks[unk20-1][CellInBlock(node)] = v;
        return;
    }
    ++unk20;
    {
        unsigned key = BlockIndex(node);
        words[key] = blocks.size();
    }
    unsigned n = blocks.size();
    blocks.resize(n+1);
    std::vector<unsigned>& newBlock = blocks[blocks.size()-1];
    unsigned zero;
    memset(&zero, 0, sizeof zero);
    newBlock.resize(256, zero);
    v = *value;
    blocks[blocks.size()-1][CellInBlock(node)] = v;
}



