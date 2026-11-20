// Candidate for 0x006FBEE0 CSAreaList::~CSAreaList

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
class wstring {
public:
    int pad[7];
    ~wstring();
};

template <class T>
class vector {
public:
    int _Alval;
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    class iterator {
    public:
        T* _Myptr;
        iterator(T* p) : _Myptr(p) {}
        T& operator*() const { return *_Myptr; }
        iterator operator+(int n) const { iterator t = *this; t._Myptr += n; return t; }
    };
    iterator begin() { return iterator(_Myfirst); }
    ~vector() { _Tidy(); }
    void _Tidy() throw();
    void resize(unsigned int newSize);
    unsigned size() const { return _Myfirst == 0 ? 0 : _Mylast - _Myfirst; }
    T& vec_at(unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return _Myfirst[i]; }
};

template <>
class vector<wstring> {
public:
    int _Alval;
    wstring* _Myfirst;
    wstring* _Mylast;
    wstring* _Myend;
    ~vector();
};
}

class CCArea {
public:
    void DestroyContents();
    virtual ~CCArea();
};

class CClientExoApp {
public:
    unsigned GetAreaById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

namespace ECBase {
template <class T>
class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    T& operator[](unsigned i) {
        if (i < this->size())
            return this->vec_at(i);
        return s_default;
    }
};
}

class CResGFF {
public:
    int padg[0x2c];
    virtual ~CResGFF();
};

class CResLST : public CResGFF {
public:
};

class CSAreaList : public CResLST {
public:
    class Entry {
    public:
        unsigned id;
        int pad[17];
    };

    virtual ~CSAreaList();
    ECBase::ECDynArray<CSAreaList::Entry> entries;   // 0xb4
    int updateCursor;   // 0xc4
    int buildCursor;    // 0xc8
    std::vector<std::wstring> prcScripts;  // 0xcc
    unsigned char prcScriptsRan;  // 0xdc
};

// FUNCTION: 0x006FBEE0
CSAreaList::~CSAreaList()
{
    CClientExoApp* app = g_clientExoApp;
    for (unsigned i = 0; i < entries.size(); ++i) {
        CCArea* area = (CCArea*)app->GetAreaById(entries[i].id);
        if (area) {
            area->DestroyContents();
            delete area;
        }
    }
    entries.resize(0);
}
