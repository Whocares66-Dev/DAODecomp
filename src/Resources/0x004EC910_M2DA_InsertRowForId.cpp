#include "C2DASource.h"  // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace Gff4 {
class TemplateView {
public:
    void* FindFieldById(unsigned int fieldId);
    int pad[4];
};
class StructReader {
public:
    StructReader() : f0(0), f1(0), f3(0) {}
    TemplateView GetTemplateView();
    int ReadDword(void* field, unsigned int* value);
    int f0, f1, f2, f3;
};
}

namespace std {
template<class T> class vector {
public:
    unsigned int size() const { return _Myfirst == 0 ? 0 : (unsigned int)(_Mylast - _Myfirst); }
    bool empty() const { return _Myfirst == 0 || size() == 0; }
    T& _At(unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(_Myfirst + n);
    }
    T& operator[](unsigned int n) {
        if (n < size()) return _At(n);
        return s_default2;
    }
    void push_back(const T& v);
    static T s_default2;
    int _Alval;
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
};
struct wstring {
    wstring();
    ~wstring();
    int pad[7];
};
}

class GameModeController {
public:
    void InsertRequest(const Gff4::StructReader& val, int index);
};



class M2DA : public C2DASource {
public:
    int InsertRowForId(int rowId);

    std::wstring unk4;
    std::vector<Gff4::StructReader> unk20;
    std::vector<void*> unk30;
    int unk40;
    int unk44;
    unsigned char unk48;
};

// FUNCTION: 0x004EC910
int M2DA::InsertRowForId(int rowId)
{
    int count = unk20.size();
    if (count == 0) {
        unk20.push_back(Gff4::StructReader());
        return 0;
    }
    int lo = -1;
    int hi = count;
    if (hi - lo > 1) {
        unsigned int value = 0;
        do {
            int mid = (lo + hi) / 2;
            Gff4::StructReader& sr = unk20[mid];
            void* field = sr.GetTemplateView().FindFieldById(0x2715);
            int val = sr.ReadDword(field, &value);
            if (rowId < val) {
                hi = mid;
            } else if (rowId <= val) {
                return -1;
            } else {
                lo = mid;
            }
        } while (hi - lo > 1);
    }
    ((GameModeController*)&unk20)->InsertRequest(Gff4::StructReader(), hi);
    return hi;
}
