// Event.h supplies a layout-only KeyWord declaration.
#define InputMapper EventKeyLayout
#include "ECInput/Event.h"  // verified class header (tools/adopt.py)
#undef InputMapper
#include "RawInputMessage.h"  // verified class header (tools/adopt.py)
#include "Input/DeviceStates.h"  // verified class header (tools/adopt.py)
#include "InputMapper/KeyWord.h"  // verified class header (tools/adopt.py)
namespace ECBase { template<class T> class ECList; }
namespace std {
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
            if (static_cast<unsigned char>(x->key.operator<(&k.word))) x = x->right;
            else { y = x; x = x->left; }
        }
        return iterator(y, this);
    }
    __forceinline iterator find(const K& k) {
        iterator where = lower_bound(k);
        return (where == end() || static_cast<unsigned char>(k.operator<(&where.node->key.word)) ? end() : where);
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

namespace Messages { bool Send(void* msg, void* receiver); }

struct Stub {
    unsigned int* GetQword_0x0(unsigned int* out);
};

namespace InputMapper {
class Mapper {
public:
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
}

__forceinline void InputMapper::Mapper::DispatchMapped(std::vector<ECInput::Event>& sink, std::vector<unsigned>& posted)
{
        for (unsigned i=0; i < sink.size(); ++i) {
            unsigned int keyStorage[2];
            InputMapper::KeyWord& key = *reinterpret_cast<InputMapper::KeyWord*>(keyStorage);
            unsigned int keyStorage2[2];
            InputMapper::KeyWord& key2 = *reinterpret_cast<InputMapper::KeyWord*>(keyStorage2);
            unsigned int local40[2];
            Stub* s = (Stub*)&sink[i];
            s->GetQword_0x0(&key.word);
            if (byKeyWithModifiers.find(key) != byKeyWithModifiers.end())
                CollectMessages(byKeyWithModifiers.operator[](&key), &posted);

            ((InputMapper::KeyWord*)((Stub*)&sink[i])->GetQword_0x0(local40))->StripModifiers(&key2);

            if (byKeyWithoutModifiers.find(key2) != byKeyWithoutModifiers.end())
                CollectMessages(byKeyWithoutModifiers.operator[](&key2), &posted);

        }
        for (unsigned int j = 0; j < posted.size(); ++j) {
            Messages::Send((void*)posted[j], receiver);
        }
        ((ECBase::ECDynArray<void*>*)&posted)->DeleteAll(false);

}

// FUNCTION: 0x0087D690
void InputMapper::Mapper::Dispatch()
{
    std::vector<ECInput::Event> sink(0);
    static_cast<Input::DeviceStates*>(Input::DeviceStates::Get())->Poll(&sink);
    std::vector<unsigned> posted(0);
    if (!remapping) {
        DispatchMapped(sink, posted);
    } else {
        static RawInputMessage s_rawInputMessage;
        unsigned int j = 0;
        unsigned int local40[2];
        for (j = 0; j < sink.size(); ++j) {
            Stub* s = (Stub*)&sink[j];
            unsigned int* q = s->GetQword_0x0(local40);
            s_rawInputMessage.unk4 = *q;
            Messages::Send(&s_rawInputMessage, receiver);
        }
    }
}
