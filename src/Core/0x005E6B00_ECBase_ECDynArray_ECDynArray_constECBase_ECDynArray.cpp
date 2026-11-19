namespace std {
class wstring {
public:
    int pad[7];
};
template <class T>
class vector {
public:
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    vector() {
        unk4 = 0;
        unk8 = 0;
        unkC = 0;
    }
    void* operator=(void* other);
    ~vector();
};
}

namespace ECBase {
class ECString {
public:
    int unk0;
};
template <class T>
class ECDynArray : public std::vector<T> {
public:
    ECDynArray(const ECDynArray& source);
};
}

// FUNCTION: 0x005E6B00
template <>
ECBase::ECDynArray<ECBase::ECDynArray<ECBase::ECString> >::ECDynArray(const ECBase::ECDynArray<ECBase::ECDynArray<ECBase::ECString> >& source)
{
    ((std::vector<std::vector<std::wstring> >*)this)->operator=(const_cast<ECDynArray*>(&source));
}
