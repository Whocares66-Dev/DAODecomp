class CCItem;

namespace std {
template<class K, class V>
struct map {
    struct _Node { _Node* _Left; };
    struct iterator {
        const map* _Mycont;
        _Node* _Ptr;
        iterator() : _Mycont(0), _Ptr(0) {}
        iterator(_Node* p, const map* c) : _Mycont(c), _Ptr(p) {}
    };
    int unk0;
    _Node* _Myhead;
    unsigned int _Mysize;
    iterator begin() { return iterator(_Myhead->_Left, this); }
    bool empty() const { return _Mysize == 0; }
};
}

class ItemIteratorImpl {
public:
    ItemIteratorImpl() {}
    virtual ~ItemIteratorImpl();
    virtual void Next() = 0;
    virtual void Previous() = 0;
    virtual void IsValid() = 0;
    virtual void Current() = 0;
    virtual void CurrentId() = 0;
    virtual void * CurrentLocation(void* outRecord) = 0;
};

class MapItemIteratorImpl : public ItemIteratorImpl {
public:
    MapItemIteratorImpl(void* map);
    virtual ~MapItemIteratorImpl();
    virtual void Next();
    virtual void Previous();
    virtual void IsValid();
    virtual void Current();
    virtual void CurrentId();
    std::map<unsigned int, CCItem*>* map;
    std::map<unsigned int, CCItem*>::iterator it;
    volatile bool valid;
};

// FUNCTION: 0x007642F0
MapItemIteratorImpl::MapItemIteratorImpl(void* pmap)
    : map((std::map<unsigned int, CCItem*>*)pmap), valid(false)
{
    std::map<unsigned int, CCItem*>* m = *(std::map<unsigned int, CCItem*>* volatile*)&map;
    if (m->empty()) {
        valid = false;
        return;
    }
    it = m->begin();
    valid = true;
}


