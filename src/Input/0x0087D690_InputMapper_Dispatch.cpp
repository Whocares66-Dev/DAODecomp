void _invalid_parameter_noinfo();

namespace ECInput {
struct Event {
    unsigned int word;
    unsigned int state;
    unsigned int extra[2];
};
}

namespace ECBase { template<class T> class ECList; }
namespace std {
template<class T> struct list { int pad[4]; };
template<class T> class vector {
public:
    vector(unsigned int n);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    __forceinline unsigned size() const {
        unsigned n = 0;
        if (first) n = last - first;
        return n;
    }
    __forceinline T& checked(unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
    __forceinline T& at(const unsigned& i) { if (first && i < size()) return checked(i); return s_default; }
    static T s_default;
    int unk0;
    T* first;
    T* last;
    T* end;
};
template<class K, class V> class map {
public:
    map(V l);
    ~map();
    int unk0;
    void* head;
    int pad[7];
    ECBase::ECList<unsigned>* operator[](K* key);
    struct Node { Node *left, *parent, *right; K key; int list[4]; unsigned char color, isnil; };
    struct iterator {
        map* owner; Node* node;
        __forceinline iterator(Node* n, map* m) : node(n) { owner=m; }
        __forceinline bool operator==(const iterator& r) const {
            if (!owner || owner != r.owner) _invalid_parameter_noinfo();
            return node == r.node;
        }
        __forceinline bool operator!=(const iterator& r) const { return !(*this == r); }
    };
    __forceinline iterator end() { return iterator((Node*)head, this); }
    __forceinline iterator lower_bound(const K& k) {
        Node* x = ((Node*)head)->parent;
        Node* y = (Node*)head;
        while (!x->isnil) {
            if (x->key.operator<(&k.word)) x = x->right;
            else { y = x; x = x->left; }
        }
        return iterator(y, this);
    }
    __forceinline iterator find(const K& k) {
        iterator where = lower_bound(k);
        return (where == end() || k.operator<(&where.node->key.word) ? end() : where);
    }
};
}

namespace ECBase {
template<class T> class ECList;
template<class T> class ECDynArray {
public:
    void DeleteAll(bool freeStorage);
};
}

namespace Messages {
class Message {
public:
    Message();
    virtual void * GetType();
    virtual void * Clone() = 0;
    virtual void * InitType();
    virtual void vf0C();
    virtual ~Message();
    virtual void Read_UInt(void* stream);
    static int s_instanceCount;
};
bool Send(void* msg, void* receiver);
}

class RawInputMessage : public Messages::Message {
public:
    RawInputMessage() : Messages::Message(), word(0) {}
    virtual void * Clone();
    unsigned int word;
};

namespace Input {
class DeviceStates {
public:
    static DeviceStates* Get();
    void Poll(std::vector<ECInput::Event>* sink);
};
}

struct Stub {
    unsigned int* GetQword_0x0(unsigned int* out);
};

class InputMapper {
public:
    struct KeyWord {
        unsigned int word;
        unsigned int state;
        bool operator<(const unsigned int* other) const;
        void* StripModifiers(void* out);
    };
    struct Entry;
    void* receiver;
    std::vector<Entry> texts;
    std::map<KeyWord, std::list<Entry*> > byKeyWithModifiers;
    std::map<KeyWord, std::list<Entry*> > byKeyWithoutModifiers;
    unsigned char remapping;
    void CollectMessages(ECBase::ECList<unsigned>* entries, std::vector<unsigned>* out);
    __forceinline void DispatchMapped(std::vector<ECInput::Event>& sink, std::vector<unsigned>& posted);
    void Dispatch();
};

__forceinline void InputMapper::DispatchMapped(std::vector<ECInput::Event>& sink, std::vector<unsigned>& posted)
{
        for (unsigned i=0; i < sink.size(); ++i) {
            InputMapper::KeyWord key;
            InputMapper::KeyWord key2;
            unsigned int local40[2];
            Stub* s = (Stub*)&sink.at(i);
            s->GetQword_0x0(&key.word);
            if (byKeyWithModifiers.find(key) != byKeyWithModifiers.end())
                CollectMessages(byKeyWithModifiers.operator[](&key), &posted);

            ((InputMapper::KeyWord*)((Stub*)&sink.at(i))->GetQword_0x0(local40))->StripModifiers(&key2);

            if (byKeyWithoutModifiers.find(key2) != byKeyWithoutModifiers.end())
                CollectMessages(byKeyWithoutModifiers.operator[](&key2), &posted);

        }
        for (unsigned int j = 0; j < posted.size(); ++j) {
            Messages::Send((void*)posted.at(j), receiver);
        }
        ((ECBase::ECDynArray<void*>*)&posted)->DeleteAll(false);

}

// FUNCTION: 0x0087D690
void InputMapper::Dispatch()
{
    std::vector<ECInput::Event> sink(0);
    Input::DeviceStates::Get()->Poll(&sink);
    std::vector<unsigned> posted(0);
    if (!remapping) {
        DispatchMapped(sink, posted);
    } else {
        static RawInputMessage s_rawInputMessage;
        unsigned int j = 0;
        unsigned int local40[2];
        for (j = 0; j < sink.size(); ++j) {
            Stub* s = (Stub*)&sink.at(j);
            unsigned int* q = s->GetQword_0x0(local40);
            s_rawInputMessage.word = *q;
            Messages::Send(&s_rawInputMessage, receiver);
        }
    }
}
