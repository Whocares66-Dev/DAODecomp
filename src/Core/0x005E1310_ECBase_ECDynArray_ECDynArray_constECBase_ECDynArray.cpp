namespace ECBase {
class ECString;
}

namespace SmartData {
template <class T> class Attribute;
}

namespace std {
template <class T>
class vector {
public:
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    vector() { unk4 = 0; unk8 = 0; unkC = 0; }
    void* operator=(void* src);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace ECBase {
template <class T>
class ECDynArray : public std::vector<T> {
public:
    ECDynArray(const ECDynArray& source);
};
}

// FUNCTION: 0x005E1310
template <>
ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString>>::ECDynArray(const ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString>>& source)
{
    std::vector<SmartData::Attribute<ECBase::ECString>>::operator=(const_cast<ECDynArray*>(&source));
}
