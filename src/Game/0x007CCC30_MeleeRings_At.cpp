extern "C" void _invalid_parameter_noinfo();

void* operator_new(unsigned int size);

class MeleeRing {
public:
    MeleeRing();
    int pad[0x14];
    static void* operator new(unsigned int size) { return operator_new(size); }
};

namespace std {
template <class T>
struct vector {
    void* _Myfirstiter;
    T* first;
    T* last;
    T* end;
    unsigned int size() const;
    void resize(unsigned int n);
    inline unsigned int _Size() const {
        return first == 0 ? 0 : (unsigned int)(last - first);
    }
    inline T& operator[](unsigned int i) {
        if (!(i < _Size()))
            _invalid_parameter_noinfo();
        return *(first + i);
    }
};
}

namespace ECBase {
template <class T>
struct ECDynArray {
    static T s_default;
};
}

class MeleeRings {
public:
    std::vector<MeleeRing*> rings;
    MeleeRing* At(unsigned int index);
    inline MeleeRing*& Slot(unsigned int i) {
        if (i < rings._Size())
            return rings[i];
        return ECBase::ECDynArray<MeleeRing*>::s_default;
    }
};

// FUNCTION: 0x007CCC30
MeleeRing* MeleeRings::At(unsigned int index)
{
    unsigned int count = rings._Size();
    if (index >= count) {
        int extra = (int)(index - count) + 1;
        rings.resize(extra + count);
    }
    for (unsigned int i = count; i < rings.size(); ++i) {
        Slot(i) = new MeleeRing();
    }
    return Slot(index);
}
