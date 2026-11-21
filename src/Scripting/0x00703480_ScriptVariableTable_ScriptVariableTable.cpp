extern "C" void __cdecl _invalid_parameter_noinfo();
class ScriptVariable;

void operator delete(void*);

namespace std {
template<class T> class vector {
public:
    vector();

    __forceinline unsigned size() const {
        return first ? static_cast<unsigned>(last - first) : 0;
    }
    __forceinline T& operator[](unsigned i) {
        if (!(i < size())) _invalid_parameter_noinfo();
        return ((volatile vector*)this)->first[i];
    }

    void _Tidy() throw() {
        if (first) {
            ::operator delete(first);
        }
        first = 0;
        last = 0;
        end = 0;
    }
    ~vector() { _Tidy(); }
    int alloc;
    T* first;
    T* last;
    T* end;
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    unsigned int GetSize() const;
    __forceinline T& operator[](unsigned i) {
        if (i < this->size()) return std::vector<T>::operator[](i);
        return s_default;
    }
    static T s_default;
};
}

class ScriptVariable {
public:
    int id;
    int unk4;
    unsigned char type;
    unsigned char pad9[3];
    void* value;
    int unk10;
    static void __cdecl FreeValue(ScriptVariable* record);
};

class ScriptVariableTable {
public:
    ~ScriptVariableTable();
    std::vector<ScriptVariable> byType[13];
    int unkD0;
};

// FUNCTION: 0x00703480
ScriptVariableTable::~ScriptVariableTable()
{
    for (unsigned int t = 0; t < 13; ++t) {
        ECBase::ECDynArray<ScriptVariable>& bucket = static_cast<ECBase::ECDynArray<ScriptVariable>&>(byType[t]);
        for (unsigned int i = 0; i < bucket.GetSize(); ++i)
            ScriptVariable::FreeValue(&bucket[i]);
    }
}
