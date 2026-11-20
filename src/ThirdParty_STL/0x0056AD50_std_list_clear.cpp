namespace std {
struct wstring { int data[7]; ~wstring(); };
template<class T> struct vector { int data[7]; void _Tidy(); };
template<class A, class B> struct pair;
template<class T> struct list;
}
void __cdecl operator_delete(void*);

namespace std {
template<class A, class B> struct pair { A first; B second; };
template<class T> struct list {
    struct Node { Node* next; Node* prev; T value; };
    int unk0;
    Node* head;
    unsigned size;
    void clear() {
        Node* p = head->next;
        head->next = head;
        head->prev = head;
        size = 0;
        if (p != head) {
            do {
                Node* next = p->next;
                std::pair<std::wstring, std::vector<void*> >* value = &p->value;
                value->second._Tidy();
                value->first.~wstring();
                operator_delete(p);
                p = next;
            } while (p != head);
        }
    }
};
}

// FUNCTION: 0x0056AD50 std::list<std::pair<std::wstring,std::vector<void*>>>::clear
template void std::list<std::pair<std::wstring, std::vector<void*> > >::clear();
