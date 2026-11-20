namespace std {
template <class T>
class vector {
public:
    void _Tidy() throw();
    ~vector() throw() { _Tidy(); }
    int pad[2];
};
}

namespace Messages {
class Observable {
public:
    virtual ~Observable();
    int pad04;
};
}

namespace SmartData {
class IAttribute {
public:
    virtual ~IAttribute() {}
};

class Attribute : public IAttribute, public std::vector<void*>, public Messages::Observable {
public:
    virtual ~Attribute();
};
}

// FUNCTION: 0x00738C10
SmartData::Attribute::~Attribute()
{
}
