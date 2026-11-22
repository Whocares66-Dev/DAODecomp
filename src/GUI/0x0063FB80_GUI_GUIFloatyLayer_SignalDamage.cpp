#include "Floaty.h"
#include "std/_Tree/const_iterator.h"

class CCObject;

namespace Core {
template<class K, class V> class Map {
public:
    struct TreeTypes : std::map<K,V> {
        typedef typename std::map<K,V>::_Nodeptr Nodeptr;
    };
    struct Iterator {
        typename std::map<K, V>::const_iterator it;
        bool valid;
    };
    __forceinline void Begin(Iterator& i) const {
        if (entries.size()) {
            i.it = entries.begin();
            i.valid = true;
        } else {
            i.valid = false;
        }
    }
    __forceinline V const& Value(const Iterator& i) const {
        return i.valid ? i.it->second : defaultValue;
    }
    __forceinline void Next(Iterator& i) const {
        if (i.valid) {
            i.it._Inc();
            const std::map<K,V>* c = (const std::map<K,V>*)i.it._Mycont;
            typename TreeTypes::Nodeptr end = entries.end()._Mynode();
            if (!c || c != &entries) _invalid_parameter_noinfo();
            if (i.it._Mynode() == end) i.valid = false;
        }
    }
    __forceinline K const& Key(const Iterator& i) const {
        return i.valid ? i.it->first : defaultKey;
    }
    __forceinline V const& Find(const K& key) const {
        // Expose VC8's hidden iterator-result argument explicitly, retaining
        // the returned result address without constructing a temporary iterator.
        typedef typename std::map<K,V>::const_iterator ConstIterator;
        typedef ConstIterator (std::map<K,V>::*FindMethod)(const K&) const;
        typedef ConstIterator* (std::map<K,V>::*RawFindMethod)(void*, const K*) const;
        FindMethod method = &std::map<K,V>::find;
        struct { const void* owner; void* ptr; } out;
        ConstIterator* r = (entries.*reinterpret_cast<RawFindMethod>(method))(&out, &key);
        const std::map<K,V>* c = (const std::map<K,V>*)r->_Mycont;
        typename TreeTypes::Nodeptr n = r->_Mynode();
        typename TreeTypes::Nodeptr head = entries.end()._Mynode();
        if (c == 0 || c != &entries) _invalid_parameter_noinfo();
        V const* vp;
        if (n != head) {
            if (c == 0) _invalid_parameter_noinfo();
            if (n == c->end()._Mynode()) _invalid_parameter_noinfo();
            vp = &n->_Myval.second;
        } else vp = &defaultValue;
        return *vp;
    }
    std::map<K, V> entries;
    K defaultKey;
    V defaultValue;
};
}

namespace GUI {
class GUIFloatyLayer {
public:
    Core::Map<unsigned, Floaty*> tree;
    void SignalDamage(CCObject* owner);
    unsigned AddFloaty(CCObject* owner, int kind);
};
}

// FUNCTION: 0x0063FB80
void GUI::GUIFloatyLayer::SignalDamage(CCObject* owner)
{
    Core::Map<unsigned, Floaty*>::Iterator i;
    unsigned id;
    for (tree.Begin(i); i.valid; tree.Next(i)) {
        if (tree.Value(i)->unk10 == owner && tree.Value(i)->IsKind(5)) {
            id = tree.Key(i);
            if (id) goto found;
            break;
        }
    }
    id = AddFloaty(owner, 5);
found:
    tree.Find(id)->OnSignalDamage(owner);
}
