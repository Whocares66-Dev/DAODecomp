namespace ECBase {
template<class T> class ECDynArray;
}

class PlotGroup;

namespace ECBase {
class ECString {
public:
    bool EqualsNoCase(ECString* other);
};
template<class T> class ECDynArray {
public:
    static T s_default;
};
}

namespace std {
template<class T> class vector {
public:
    vector(void* other);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int size() const { return first == 0 ? 0 : ((int)((char*)last - (char*)first)) >> 2; }
    __forceinline void*& At(unsigned int i) {
        return (first == 0 || !(i < (unsigned int)size()))
            ? (void*&)ECBase::ECDynArray<PlotGroup*>::s_default
            : (void*&)first[i];
    }
    int unk00;
    void** first;
    void** last;
    void** end;
};
}

class Stub {
public:
    void* GetAddress_0xC();
};

class Journal {
public:
    char pad0[0xa0];
    Stub plotGroups;
    void* FindGroup(void* name);
};

// FUNCTION: 0x006F13B0
void* Journal::FindGroup(void* name)
{
    std::vector<void*> groups(plotGroups.GetAddress_0xC());
    for (unsigned int i = 0; i < (unsigned int)groups.size(); ++i) {
        bool eq = ((ECBase::ECString*)((Stub*)((char*)groups.At(i) + 0x58))->GetAddress_0xC())->EqualsNoCase((ECBase::ECString*)name);
        if (eq) {
            return groups.At(i);
        }
    }
    return 0;
}
