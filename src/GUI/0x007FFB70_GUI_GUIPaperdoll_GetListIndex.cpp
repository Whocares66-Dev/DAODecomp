// Candidate for 0x007FFB70 GUI::GUIPaperdoll::GetListIndex.

namespace std {
template <class T>
class vector {
public:
    int pad[4];
    int VectorIndexOf(void* name);
    ~vector();
};
class wstring {
public:
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

namespace GUI {
// keeps its own GUIPaperdoll: C2039 'GetListIndex' : is not a member of 'GUI::GUIPaperdoll'
class GUIPaperdoll {
public:
    float GetListIndex(void* name, std::vector<std::wstring> list);
};
}

// FUNCTION: 0x007FFB70
float GUI::GUIPaperdoll::GetListIndex(void* name, std::vector<std::wstring> list)
{
    unsigned int idx = list.VectorIndexOf(name);
    if (idx == 0xffffffff) {
        return 0.0f;
    }
    return (float)idx;
}
