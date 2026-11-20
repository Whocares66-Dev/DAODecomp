class FirstMember12 {
public:
    int a, b, c;
    FirstMember12(const FirstMember12& other);
    ~FirstMember12();
};

class FaceFXRefPtr {
public:
    int a, b, c;
    FaceFXRefPtr(const FaceFXRefPtr& other);
};

class UnknownPair {
public:
    UnknownPair(const UnknownPair& other);
    FirstMember12 first;
    FaceFXRefPtr second;
    ~UnknownPair();
};

// FUNCTION: 0x00A0E710
UnknownPair::UnknownPair(const UnknownPair& source)
    : first(source.first), second(source.second)
{
}
