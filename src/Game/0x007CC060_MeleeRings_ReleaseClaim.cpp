extern "C" void _invalid_parameter_noinfo();

class MeleeRing;

namespace std {
template <class T>
struct vector {
    void* _Myfirstiter;
    T* first;
    T* last;
    T* end;
    unsigned int size() const;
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

class MeleeRing {
public:
    void ReleaseClaim(unsigned int id);
};

class MeleeRings {
public:
    MeleeRings();
    ~MeleeRings();
    void DestroyRings();
    std::vector<MeleeRing*> rings;
    void ReleaseClaim(unsigned int id);
    inline MeleeRing*& At(unsigned int i) {
        if (i < rings._Size())
            return rings[i];
        return ECBase::ECDynArray<MeleeRing*>::s_default;
    }
};

// FUNCTION: 0x007CC060
void MeleeRings::ReleaseClaim(unsigned int id)
{
    for (unsigned int i = 0; i < rings.size(); ++i) {
        At(i)->ReleaseClaim(id);
    }
}
