struct Node { Node* next; Node* prev; };
void _invalid_parameter_noinfo();
namespace std {
template<class T> class list;
template<class T> struct iterator {
    list<T>* owner; Node* node;
    iterator& operator++() { if (!owner) _invalid_parameter_noinfo(); if (node == owner->head) _invalid_parameter_noinfo(); node = node->next; return *this; }
    iterator& operator--() { if (!owner) _invalid_parameter_noinfo(); node = node->prev; if (node == owner->head) _invalid_parameter_noinfo(); return *this; }
};
template<class T> class list { public: int unk0; Node* head; __forceinline iterator<T> end() { iterator<T> i; i.owner = this; i.node = head; return i; } void push_back(const T&); iterator<T> insert(iterator<T>, const T&); };
template<class A, class B> struct pair { A first; B second; pair(); };
}
class ClientAIMaster { public: std::list<void*> objectIds; template<class T> std::pair<std::iterator<T>,bool> InsertListElementAfter(const T& value, const std::pair<std::iterator<T>,bool>& position); };
// FUNCTION: 0x00649CF0
template<> std::pair<std::iterator<void*>,bool> ClientAIMaster::InsertListElementAfter<void*>(void* const& value, const std::pair<std::iterator<void*>,bool>& position) {
    std::pair<std::iterator<void*>,bool> result;
    if (position.second) {
        result.first = position.first;
        ++result.first;
        result.first = objectIds.insert(result.first, value);
        goto done;
    }
    objectIds.push_back(value);
    result.first = objectIds.end();
    --result.first;
done:
    result.second = true;
    return result;
}

