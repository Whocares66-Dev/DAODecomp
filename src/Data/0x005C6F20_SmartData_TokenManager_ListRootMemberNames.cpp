extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class E> struct char_traits;
template<class E> class allocator;
template<class E, class Tr = char_traits<E>, class A = allocator<E> > class basic_string;
typedef basic_string<wchar_t> wstring;

template<class T> class vector {
public:
    int alval;
    T* first;
    T* last;
    T* end_;

    void push_back(const T& value);

    __forceinline unsigned int size() const {
        return first == 0 ? 0 : static_cast<unsigned int>(last - first);
    }

    __forceinline const T& operator[](unsigned int i) const {
        if (!(i < size()))
            _invalid_parameter_noinfo();
        return first[i];
    }
};
}

namespace SmartData { class IAttribute; struct MemberNode; }
extern SmartData::IAttribute* DAT_00c32608;

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    const T& GetAt(unsigned int i) const;

    __forceinline void Add(const T& value) {
        this->push_back(value);
    }
};

template<>
__forceinline SmartData::IAttribute* const& ECDynArray<SmartData::IAttribute*>::GetAt(unsigned int i) const {
    return i < size() ? (*this)[i] : DAT_00c32608;
}
}

namespace SmartData {

class MemberIterator {
public:
    MemberIterator(IAttribute* owner);
    virtual ~MemberIterator();
    void MoveNext();
    bool IsValid();
    const std::wstring& GetName() const;
    IAttribute* owner;
    MemberNode* current;
};

class TokenManager {
public:
    virtual int* GetName();
    int pad0[(0x40 - 4) / 4];
    ECBase::ECDynArray<IAttribute*> lookups;
    void ListRootMemberNames(ECBase::ECDynArray<std::wstring>& outNames);
};

}

// FUNCTION: 0x005C6F20
void SmartData::TokenManager::ListRootMemberNames(ECBase::ECDynArray<std::wstring>& outNames)
{
    for (unsigned int i = 0; i < lookups.size(); ++i) {
        for (MemberIterator it(lookups.GetAt(i)); it.IsValid(); it.MoveNext()) {
            outNames.Add(it.GetName());
        }
    }
}
