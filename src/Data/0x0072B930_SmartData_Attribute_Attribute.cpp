namespace std {
template <class T>
class vector {
public:
    void _Tidy() throw();
    ~vector() throw() { _Tidy(); }
    int pad[4];
};
}

namespace Messages {
class Observable {
public:
    virtual void vf00();
    ~Observable();
    int pad[1];
};
}

namespace SmartData {
class IAttribute {
public:
    virtual ~IAttribute() {}
};

// stand-in for Messages::Observable at +4 without its destructor (the compiler would call it itself)
class ObservableStub {
public:
    virtual void vf00();
    int pad[1];
};

class Attribute : public IAttribute, public ObservableStub, public std::vector<void*> {
public:
    virtual ~Attribute();
};
}

// FUNCTION: 0x0072B930
SmartData::Attribute::~Attribute()
{
    ((Messages::Observable*)((char*)this + 4))->~Observable();
}
