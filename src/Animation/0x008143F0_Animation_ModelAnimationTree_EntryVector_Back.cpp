void __cdecl _invalid_parameter_noinfo();

namespace Animation {
namespace ModelAnimationTree {

class Entry {
public:
    Entry(bool flag, float value);
    Entry(const Entry& other);
    ~Entry();
    char pad0[0x34];
};

}
}

namespace ECBase {
template<class T>
struct ECDynArray {
    int unk0;
    static ECDynArray<T> s_default;
};
}

namespace std {
template<class T>
struct vector {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    vector() { unk4 = 0; unk8 = 0; unkC = 0; }
    void resize(unsigned int n, T value);
    ~vector();
};
}

namespace Animation {
namespace ModelAnimationTree {

class EntryVector : public std::vector<Entry> {
public:
    Entry* Back();
};

// Checked iterator in the shape of the sibling 0x00814460 (VC8 _Vector_const_iterator with _SECURE_SCL)
struct CheckedEntryIterator {
    const EntryVector* _Mycont;
    Entry* _Myptr;

    __forceinline CheckedEntryIterator(Entry* p, const EntryVector* c) {
        if (!(c != 0 && (Entry*)c->unk4 <= p && p <= (Entry*)c->unk8)) {
            _invalid_parameter_noinfo();
        }
        _Mycont = c;
        _Myptr = p;
    }

    __forceinline CheckedEntryIterator operator-(int off) const {
        CheckedEntryIterator tmp = *this;
        if (!(tmp._Mycont != 0)) {
            _invalid_parameter_noinfo();
        }
        if (!(tmp._Myptr - off <= (Entry*)tmp._Mycont->unk8 && tmp._Myptr - off >= (Entry*)tmp._Mycont->unk4)) {
            _invalid_parameter_noinfo();
        }
        tmp._Myptr -= off;
        return tmp;
    }

    Entry& operator*() const {
        if (!(_Mycont != 0)) {
            _invalid_parameter_noinfo();
        }
        if (!(_Myptr < (Entry*)_Mycont->unk8)) {
            _invalid_parameter_noinfo();
        }
        return *_Myptr;
    }
};

// FUNCTION: 0x008143F0
Entry* EntryVector::Back()
{
    if (this->unk4 != 0) {
        Entry* end = (Entry*)this->unk8;
        int diff = (unsigned)end - this->unk4;
        if (diff / 0x34 != 0) {
            CheckedEntryIterator it(end, this);
            return &*(it - 1);
        }
    }
    return (Entry*)&ECBase::ECDynArray<Entry>::s_default;
}

}
}
