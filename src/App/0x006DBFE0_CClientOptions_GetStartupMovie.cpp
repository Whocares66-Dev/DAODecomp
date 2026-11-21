extern "C" void __cdecl _invalid_parameter_noinfo();
namespace ECBase { class ECString; }
namespace SmartData {
    struct NoMemberLookup; struct InternalStorage; struct ObserverNotification;
    template<class T, class L, class S, class N> class Attribute {
    public:
        int d[10];
        T& Get();
    };
}

class Stub {
public:
    void* GetAddress_0xC();
};

namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* m_first;
    T* m_last;
    static T s_default;
    int GetCount() const { return m_first == 0 ? 0 : (int)(m_last - m_first); }
    T& operator[](unsigned int i) { if (!(i < (unsigned int)GetCount())) _invalid_parameter_noinfo(); return m_first[i]; }
    T& GetAt(unsigned int i)
    {
        if (i < (unsigned int)GetCount())
            return (*this)[i];
        return s_default;
    }
};
}

typedef SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> StrAttr;

class CClientOptions {
public:
    char pad0[0x884];
    ECBase::ECDynArray<StrAttr> m_startupMovies;
    ECBase::ECString& GetStartupMovie(unsigned int index);
};

// FUNCTION: 0x006DBFE0
ECBase::ECString& CClientOptions::GetStartupMovie(unsigned int index)
{
    return m_startupMovies.GetAt(index).Get();
}
