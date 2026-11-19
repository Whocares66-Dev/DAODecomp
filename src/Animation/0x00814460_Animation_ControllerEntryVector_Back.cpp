void __cdecl _invalid_parameter_noinfo();

namespace Animation {

struct ControllerEntry {
    int data[5];
};

class ControllerEntryVector {
public:
    int unk0;
    ControllerEntry* first;   // +4
    ControllerEntry* last;    // +8

    ControllerEntry* Back();
    static ControllerEntry s_default;
};

}

// Checked iterator in the shape of VC8 <vector> _Vector_const_iterator with _SECURE_SCL
// (no iterator debugging): the constructor, operator-(n), and operator* validate as the game's did.
struct CheckedEntryIterator {
    const Animation::ControllerEntryVector* _Mycont;   // base class _Iterator_base holds this first
    Animation::ControllerEntry* _Myptr;

    __forceinline CheckedEntryIterator(Animation::ControllerEntry* p, const Animation::ControllerEntryVector* c) {
        if (!(c != 0 && c->first <= p && p <= c->last)) {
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
        if (!(tmp._Myptr - off <= tmp._Mycont->last && tmp._Myptr - off >= tmp._Mycont->first)) {
            _invalid_parameter_noinfo();
        }
        tmp._Myptr -= off;
        return tmp;
    }

    Animation::ControllerEntry& operator*() const {
        if (!(_Mycont != 0)) {
            _invalid_parameter_noinfo();
        }
        if (!(_Myptr < _Mycont->last)) {
            _invalid_parameter_noinfo();
        }
        return *_Myptr;
    }
};

// FUNCTION: 0x00814460
Animation::ControllerEntry* Animation::ControllerEntryVector::Back()
{
    ControllerEntry* begin = first;
    if (begin != 0) {
        ControllerEntry* end = last;
        if (end - begin != 0) {
            CheckedEntryIterator it(last, this);
            return &*(it - 1);
        }
    }
    return &s_default;
}
