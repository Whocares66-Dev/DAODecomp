namespace SmartData {
template<class A, class B, class C, class D> class Attribute {
public:
    Attribute(const unsigned int& value);
    Attribute(const Attribute& o);
    int pad[4];
};
}

namespace std {
template<class T> class vector {
public:
    vector() { unk4 = 0; unk8 = 0; unkC = 0; }
    ~vector();
    void resize(unsigned int newSize, T v);
    int pad0;
    int unk4;
    int unk8;
    int unkC;
};
}

namespace ECBase {
typedef SmartData::Attribute<unsigned int, int, int, int> AttrT;
template<class T> class ECDynArray : public std::vector<T> {
public:
    ECDynArray(unsigned int count);
};
}

// FUNCTION: 0x0076B590
namespace ECBase {
template<> ECDynArray<ECBase::AttrT>::ECDynArray(unsigned int count)
{
    if (count > 0) {
        unsigned int zero = 0;
        resize(count, AttrT(zero));
    }
}
}
