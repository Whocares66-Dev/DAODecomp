// Candidate for 0x00802220 WStringVector_DefaultConstruct. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace std {
class wstring {
public:
    wstring();
};

template<class T>
class vector {
public:
    explicit vector(unsigned int count = 0);
};
}

class WStringVector {
public:
    void DefaultConstruct();
};

// FUNCTION: 0x00802220
void WStringVector::DefaultConstruct()
{
    std::vector<std::wstring>* v = reinterpret_cast<std::vector<std::wstring>*>(this);
    v->std::vector<std::wstring>::vector(0);
}
