namespace Gff4 {
class TemplateView {
public:
    int GetFieldCount() const;
    int pad[4];
};

class StructReader {
public:
    TemplateView GetTemplateView();
    int ReadDwordById(unsigned int fieldId, unsigned int* value);
    void* image;
    unsigned int imageSize;
    int unk8;
    char* dataPtr;
};
}

extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    bool empty() const { return first == 0 || size() == 0; }
    T& _At(unsigned int n) { if (!(n < size())) _invalid_parameter_noinfo(); return *(first + n); }
    T& operator[](unsigned int n) { if (n < size()) return _At(n); return s_default2; }
    T& at(unsigned int index);
    static T s_default2;
    int pad0;
    T* first;
    T* last;
    T* end;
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
    virtual bool GetCellTypeByRowId(int rowId, unsigned int columnHash, int* out) = 0;
    virtual bool GetCellTypeByIndices(int rowIndex, int columnIndex, int* out) = 0;
};

class M2DA : public C2DASource {
public:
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

    int pad4[7];
    std::vector<Gff4::StructReader> unk20;
    std::vector<void*> unk30;
    int unk40;
    int unk44;
    unsigned char unk48;
};

// FUNCTION: 0x004EC420
bool M2DA::GetIntByIndices(int rowIndex, int columnIndex, int* out)
{
    if (!unk20.empty() && rowIndex < (int)unk20.size()) {
        if (columnIndex < unk20[rowIndex].GetTemplateView().GetFieldCount()) {
            unsigned int def = 0;
            *out = unk20.at(rowIndex).ReadDwordById(columnIndex + 0x2715, &def);
            return true;
        }
    }
    return false;
}
