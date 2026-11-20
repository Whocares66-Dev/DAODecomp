#include <stddef.h>

void __cdecl _invalid_parameter_noinfo();
extern unsigned int DAT_00AF0F9C;

namespace std {
template<class K, class V> struct map {
    struct Node {
        Node* left;
        Node* parent;
        Node* right;
        K key;
        V value;
    };

    struct iterator {
        map* owner;
        Node* node;
    };

    void* unk0;
    Node* head;
    unsigned int size;

    iterator erase(iterator pos);
    iterator erase(iterator first, iterator last);

    __forceinline ~map() {
        iterator first = { this, head->left };
        iterator last = { this, head };
        erase(first, last);
        operator delete(head);
        head = 0;
        size = 0;
    }
};
}

template<class K, class V> struct Map : std::map<K, V> {
    struct Result {
        typename std::map<K, V>::iterator it;
        bool found;
    };

    Result TryFind(const K& key);
};

namespace Gff4 {
class Block {
public:
    typedef Map<unsigned int, Block*> Children;
    char pad0[0x14];
    Children* children;

    void Clear();
    void WriteUint32(unsigned int offset, unsigned int* value);
    bool FUN_004DC680(unsigned int offset);
};
}

// Deletes the child at this offset and writes the null block reference into the field.
// FUNCTION: 0x004DC680
bool Gff4::Block::FUN_004DC680(unsigned int offset) {
    if (children) {
        Children::iterator it;
        bool found;
        {
            Children::Result result = children->TryFind(offset);
            found = result.found;
            if (found) {
                it = result.it;
            }
        }
        if (found) {
            std::map<unsigned int, Block*>* owner = it.owner;
            if (!owner)
                _invalid_parameter_noinfo();
            Children::Node* node = it.node;
            if (node == owner->head)
                _invalid_parameter_noinfo();
            Block* child = node->value;
            if (child) {
                child->Clear();
                delete child;
            }
            children->erase(it);
        }
        if (children->size == 0) {
            delete children;
            children = 0;
        }
    }
    WriteUint32(offset, &DAT_00AF0F9C);
    return true;
}
