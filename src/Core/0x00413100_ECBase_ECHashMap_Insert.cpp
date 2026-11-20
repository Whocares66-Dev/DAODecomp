namespace SmartData { struct IAttribute; }
void _invalid_parameter_noinfo();

namespace std {
template<class A, class B> struct pair {
    A first;
    B second;
    pair(const A& a, const B& b) : first(a), second(b) {}
};
}

namespace stdext {
template<class K, class V> struct hash_map {
    struct Node { Node* next; Node* prev; K first; V second; };
    struct List;
    struct _Iterator_base {
        const List* _Mycont;
        _Iterator_base() : _Mycont(0) {}
    };
    struct iterator : public _Iterator_base {
        Node* _Ptr;
        iterator() : _Ptr(0) {}
        iterator(Node* n, const List* o) : _Ptr(n) { this->_Mycont = o; }
        bool operator==(const iterator& right) const {
            if (this->_Mycont == 0 || this->_Mycont != right._Mycont)
                _invalid_parameter_noinfo();
            return _Ptr == right._Ptr;
        }
        bool operator!=(const iterator& right) const {
            return !(*this == right);
        }
    };
    struct List {
        int unk0;
        Node* _Myhead;
        unsigned _Mysize;
        bool empty() const { return _Mysize == 0; }
        iterator end() { return iterator(_Myhead, this); }
    };
    int pad0;
    List _List;
    bool empty() const { return _List.empty(); }
    iterator end() { return _List.end(); }
    iterator lower_bound(const K& key);
    iterator find(const K& key) { return lower_bound(key); }
    std::pair<iterator, bool> FUN_00827140(const std::pair<K, V>& val);
};
}

namespace ECBase {
template<class K> struct ECHashParams {};
template<class K, class V, class P> struct ECHashMap : stdext::hash_map<K, V> {
    void __cdecl Insert(K key, V value);
};
}

// FUNCTION: 0x00413100
void __cdecl ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >::Insert(unsigned int key, SmartData::IAttribute* value)
{
    if (!empty()) {
        if (find(key) != end())
            return;
    }
    FUN_00827140(std::pair<unsigned int, SmartData::IAttribute*>(key, value));
}
