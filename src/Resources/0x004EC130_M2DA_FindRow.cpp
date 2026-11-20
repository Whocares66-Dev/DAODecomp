extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
struct wstring {
    wstring();
    wstring(const wstring& other);
    ~wstring();
    wstring& operator=(const wstring& other);
    int pad[7];
};
}

namespace Gff4 {
class TemplateView {
public:
    void* FindFieldById(unsigned int fieldId);
    int pad[4];
};
class StructReader {
public:
    TemplateView* GetTemplateView(void* out);
    unsigned int ReadDword(void* field, unsigned int* value);
    int pad[4];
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
    T& at(unsigned int index);
    static T s_default2;
    int _Alval;
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
};
}

class C2DASource {
public:
    virtual ~C2DASource();
    virtual bool IsLoaded() = 0;
    virtual bool Load() = 0;
    virtual bool Reset() = 0;
    virtual unsigned int GetColumnCount() = 0;
    virtual void vf14() = 0;
    virtual int FindColumn(unsigned int columnHash) = 0;
    virtual int FindRow(int rowId) = 0;
    virtual bool GetStringByRowId(int rowId, unsigned int columnHash, void* out) = 0;
    virtual bool GetFloatByRowId(int rowId, unsigned int columnHash, float* out) = 0;
    virtual bool GetIntByRowId(int rowId, unsigned int columnHash, int* out) = 0;
    virtual bool GetBoolByRowId(int rowId, unsigned int columnHash, unsigned char* out) = 0;
    virtual bool GetStringByIndices(int rowIndex, int columnIndex, void* out) = 0;
    virtual bool GetFloatByIndices(int rowIndex, int columnIndex, float* out) = 0;
    virtual bool GetIntByIndices(int rowIndex, int columnIndex, int* out) = 0;
    virtual bool GetBoolByIndices(int rowIndex, int columnIndex, unsigned char* out) = 0;
    virtual bool GetStringByRowIndex(unsigned int rowIndex, unsigned int columnHash, void* out) = 0;
    virtual bool GetFloatByRowIndex(unsigned int rowIndex, unsigned int columnHash, void* out) = 0;
    virtual bool GetIntByRowIndex(int rowIndex, unsigned int columnHash, int* out) = 0;
    virtual bool GetBoolByRowIndex(int rowIndex, unsigned int columnHash, unsigned char* out) = 0;
    virtual bool GetCellTypeByRowId(unsigned int rowId, unsigned int columnHash, void* out) = 0;
    virtual bool GetCellTypeByIndices(int rowIndex, int columnIndex, int* out) = 0;
};

class M2DA : public C2DASource {
public:
    M2DA(void* name);
    virtual ~M2DA();
    virtual bool IsLoaded();
    virtual bool Load();
    virtual bool Reset();
    virtual unsigned int GetColumnCount();
    virtual void vf14();
    virtual int FindColumn(unsigned int columnHash);
    virtual int FindRow(int rowId);
    virtual bool GetStringByRowId(int rowId, unsigned int columnHash, void* outWString);
    virtual bool GetFloatByRowId(int rowId, unsigned int columnHash, float* out);
    virtual bool GetIntByRowId(int rowId, unsigned int columnHash, int* out);
    virtual bool GetBoolByRowId(int rowId, unsigned int columnHash, unsigned char* out);
    virtual bool GetStringByIndices(int rowIndex, int columnIndex, void* outWString);
    virtual bool GetFloatByIndices(int rowIndex, int columnIndex, float* out);
    virtual bool GetIntByIndices(int rowIndex, int columnIndex, int* out);
    virtual bool GetBoolByIndices(int rowIndex, int columnIndex, unsigned char* out);
    virtual bool GetStringByRowIndex(unsigned int rowIndex, unsigned int columnHash, void* out);
    virtual bool GetFloatByRowIndex(unsigned int rowIndex, unsigned int columnHash, void* out);
    virtual bool GetIntByRowIndex(int rowIndex, unsigned int columnHash, int* out);
    virtual bool GetBoolByRowIndex(int rowIndex, unsigned int columnHash, unsigned char* out);
    virtual bool GetCellTypeByRowId(unsigned int rowId, unsigned int columnHash, void* out);
    virtual bool GetCellTypeByIndices(int rowIndex, int columnIndex, int* out);

    std::wstring unk4;
    std::vector<Gff4::StructReader> unk20;
    std::vector<void*> unk30;
    int unk40;
    int unk44;
    unsigned char unk48;
};

// FUNCTION: 0x004EC130
int M2DA::FindRow(int rowId)
{
    int buf[4];
    unsigned int local14;
    std::vector<Gff4::StructReader>& rows = unk20;
    int count = rows.size();
    if (count == 0) {
        return -1;
    }
    int lo = -1;
    int hi = count - 1;
    if (1 < hi - lo) {
        local14 = 0;
        do {
            int mid = (hi + lo) / 2;
            Gff4::StructReader& el = rows[mid];
            void* f = el.GetTemplateView(buf)->FindFieldById(0x2715);
            int v = el.ReadDword(f, &local14);
            if (rowId <= v) {
                hi = mid;
            } else {
                lo = mid;
            }
        } while (1 < hi - lo);
    }
    local14 = 0;
    Gff4::StructReader& el = rows[hi];
    void* f = el.GetTemplateView(buf)->FindFieldById(0x2715);
    if ((int)el.ReadDword(f, &local14) == rowId) {
        return hi;
    }
    return -1;
}
