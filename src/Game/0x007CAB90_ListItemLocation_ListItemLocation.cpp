namespace SmartData {
class Attribute {
public:
    ~Attribute();
    int pad[4];
};
}

namespace std {
template <class T>
class vector {
public:
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int pad[4];
};
}

namespace ECBase {
template <class T>
class ECDynArray : public std::vector<void*> {
public:
    void DeleteAllVirtual(unsigned char freeStorage);
};
}

struct unk_ptr {};

class ItemLocation {
public:
    virtual ~ItemLocation();
    int ownerId;
};

class ListItemLocation : public ItemLocation {
public:
    virtual ~ListItemLocation();
    ECBase::ECDynArray<unk_ptr> items;   // +8
    SmartData::Attribute itemCount;      // +0x18
    SmartData::Attribute maxItems;       // +0x28
    SmartData::Attribute sortMode;       // +0x38
};

// FUNCTION: 0x007CAB90
ListItemLocation::~ListItemLocation()
{
    items.DeleteAllVirtual(0);
}
