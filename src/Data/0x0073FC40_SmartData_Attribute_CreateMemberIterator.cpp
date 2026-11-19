class PlotItems;

void* __cdecl operator_new(unsigned int size);

namespace SmartData {

class MemberIteratorImpl {
public:
    virtual ~MemberIteratorImpl() {}
};

template <class T>
class PointerArrayMemberIteratorImpl : public MemberIteratorImpl {
public:
    PointerArrayMemberIteratorImpl(T* o) : owner(o), index(0) {}
    T* owner;
    int index;
};

class Attribute {
public:
    int pad0[3];
    PlotItems* value0C;
    void* CreateMemberIterator();
};

}

// FUNCTION: 0x0073FC40
void* SmartData::Attribute::CreateMemberIterator()
{
    PlotItems* v = value0C;
    if (v != 0)
    {
        return new PointerArrayMemberIteratorImpl<PlotItems>(v);
    }
    return 0;
}
