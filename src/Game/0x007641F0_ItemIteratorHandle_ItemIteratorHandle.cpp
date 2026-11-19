// Stand-in for the polymorphic iterator object owned by the handle.
class ItemIterator {
public:
    virtual ~ItemIterator();
};

class ItemIteratorHandle {
public:
    ItemIteratorHandle(class ItemContainer* container);
    ~ItemIteratorHandle();
    ItemIterator* handle;
};

// FUNCTION: 0x007641F0
ItemIteratorHandle::~ItemIteratorHandle()
{
    delete handle;
}
