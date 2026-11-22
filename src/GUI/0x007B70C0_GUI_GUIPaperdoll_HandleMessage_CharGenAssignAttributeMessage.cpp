#include "CharGenAssignAttributeMessage.h"  // verified class header (tools/adopt.py)
void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class K, class V> struct pair {
    K first;
    V second;
};

template<class K, class V> struct map {
    typedef pair<const K, V> value_type;
    struct Node {
        Node* left;
        Node* parent;
        Node* right;
        value_type entry;
    };
    void* unk0;
    Node* head;
    unsigned size;

    struct iterator {
        map* owner;
        Node* node;

        __forceinline value_type* operator->() const {
            if (!owner)
                _invalid_parameter_noinfo();
            if (node == owner->head)
                _invalid_parameter_noinfo();
            return &node->entry;
        }
    };
    pair<iterator, bool> insert(const value_type&);
    iterator erase(iterator);
};
}

template<class K, class V> struct Map : std::map<K, V> {
    typedef std::pair<typename std::map<K, V>::iterator, bool> Result;
    Result TryFind(const K&);
};

namespace GUI {
class GUIPaperdoll {
public:
    char pad0[0xdc];
    typedef Map<unsigned, int> AttributeMap;
    AttributeMap tree;
    bool HandleMessage_CharGenAssignAttributeMessage(const CharGenAssignAttributeMessage* msg);
};
}

// FUNCTION: 0x007B70C0
bool GUI::GUIPaperdoll::HandleMessage_CharGenAssignAttributeMessage(const CharGenAssignAttributeMessage* msg)
{
    AttributeMap::Result lookup;
    {
        AttributeMap::Result tmp = tree.TryFind(reinterpret_cast<const unsigned&>(msg->field8));
        lookup = tmp;
    }
    if (!lookup.second) {
        AttributeMap::value_type entry = {reinterpret_cast<const unsigned&>(msg->field8), msg->fieldC};
        tree.insert(entry);
        return true;
    }
    AttributeMap::iterator& it = lookup.first;
    int& assigned = it->second;
    assigned = msg->fieldC + it->second;
    if (!it->second)
        tree.erase(it);
    return true;
}
