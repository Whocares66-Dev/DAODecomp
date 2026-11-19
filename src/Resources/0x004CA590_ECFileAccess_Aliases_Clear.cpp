namespace std {
class wstring {
public:
    int pad0[7];
    wstring();
    ~wstring();
};

template<class T> class auto_ptr {
public:
    T* _Myptr;
    auto_ptr(T* p) : _Myptr(p) {}
    ~auto_ptr() { delete _Myptr; }
};
}

namespace ECFileAccess {
    struct AliasNode {
        std::wstring key;
        std::wstring value;
        AliasNode* next;
        ~AliasNode() {}
    };

    class Aliases {
    public:
        AliasNode* head;
        void Clear();
    };
}

// FUNCTION: 0x004CA590
void ECFileAccess::Aliases::Clear()
{
    for (AliasNode* node = head; node != 0; node = head) {
        head = node->next;
        std::auto_ptr<ECFileAccess::AliasNode> guard(node);
    }
    head = 0;
}
