#include "Floaty.h"  // verified class header (tools/adopt.py)
#include "std/_Tree/const_iterator.h"  // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo();

class CCObject;
namespace Core {
template<class K, class V> class Map {
public:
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
            ++i.it;
            if (i.it == entries.end()) i.valid = false;
        }
    }
    __forceinline K const& Key(const Iterator& i) const {
        return i.valid ? i.it->first : defaultKey;
    }
    __forceinline V const& Find(const K& key) const {
        typedef std::map<K,V> Entries;
        struct NodeTypes : Entries { typedef typename Entries::_Nodeptr Nodeptr; };
        typedef typename Entries::const_iterator ConstIterator;
        typedef ConstIterator (Entries::*FindMethod)(const K&) const;
        typedef ConstIterator* (Entries::*FindWithResult)(ConstIterator*, const K*) const;
        unsigned out[sizeof(ConstIterator) / sizeof(unsigned)];
        // VC8 returns the iterator through a caller-provided result buffer.
        FindMethod findMethod = &Entries::find;
        ConstIterator* r = (entries.*reinterpret_cast<FindWithResult>(findMethod))((ConstIterator*)out, &key);
        const Entries* c = (const Entries*)r->_Mycont;
        typename NodeTypes::Nodeptr n = r->_Mynode();
        typename NodeTypes::Nodeptr head = entries.end()._Mynode();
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
    void ShowFloatyIcon(CCObject* owner, void* icon);
    void RemoveFloaty(unsigned* id);
    unsigned AddFloaty(CCObject* owner, int kind);
};
}

// FUNCTION: 0x0063FCF0
void GUI::GUIFloatyLayer::ShowFloatyIcon(CCObject* owner, void* icon)
{
    Core::Map<unsigned, Floaty*>::Iterator i;
    for (tree.Begin(i); i.valid; tree.Next(i)) {
        if (tree.Value(i)->unk10 == owner && tree.Value(i)->IsKind(3)) {
            unsigned id = tree.Key(i);
            if (id > 0) RemoveFloaty((unsigned*)id);
            break;
        }
    }
    if (((int*)icon)[5]) {
        owner = (CCObject*)AddFloaty(owner, 3);
        Floaty* f = tree.Find(*(unsigned*)&owner);
        if (f) f->SetIcon((const std::wstring*)icon);
    }
}

