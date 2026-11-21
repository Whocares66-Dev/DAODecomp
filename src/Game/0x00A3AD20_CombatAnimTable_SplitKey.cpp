// Candidate for 0x00A3AD20 CombatAnimTable::SplitKey.

void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T> class ECDynArray {
public:
    static T s_default;
};
}

namespace std {
template<class T> class vector {
public:
    struct iterator { void* cont; T* ptr; };
    int unk0;
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    unsigned int size();
    iterator insert(iterator where, const T& val);
    unsigned int capacity() const { return _Myfirst == 0 ? 0 : (unsigned int)(_Myend - _Myfirst); }
    unsigned int isize() const { return _Myfirst == 0 ? 0 : (unsigned int)(_Mylast - _Myfirst); }
    iterator end() {
        iterator it;
        T* p = _Mylast;
        if (!(_Myfirst <= p))
            _invalid_parameter_noinfo();
        it.cont = this;
        it.ptr = p;
        return it;
    }
    void push_back(const T& val) {
        if (isize() < capacity()) {
            T* p = _Mylast;
            *p = val;
            _Mylast = p + 1;
        } else {
            insert(end(), val);
        }
    }
    // checked vector::operator[] inside ECDynArray's range-checked accessor
    T& at(unsigned int i) {
        if (i < isize()) {
            if (!(i < isize()))
                _invalid_parameter_noinfo();
            return *(_Myfirst + i);
        }
        return *(T*)&ECBase::ECDynArray<int>::s_default;
    }
};
}

class CombatAnimTable {
public:
    static void __stdcall SplitKey(unsigned int key, std::vector<unsigned int>* widths, int totalBits, std::vector<unsigned int>* outValues);
};

// FUNCTION: 0x00A3AD20
void __stdcall CombatAnimTable::SplitKey(unsigned int key, std::vector<unsigned int>* widths, int totalBits, std::vector<unsigned int>* outValues)
{
    int bits = totalBits;
    for (unsigned int i = 0; i < widths->size(); ++i) {
        bits -= widths->at(i);
        unsigned int& w = widths->at(i);
        int value = ((int)key >> bits) & ((1 << w) - 1);
        outValues->push_back(reinterpret_cast<const unsigned&>(value));
    }
}
