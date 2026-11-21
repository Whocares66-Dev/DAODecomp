#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)
class C2DASource {
public:
    virtual ~C2DASource();
    virtual bool IsLoaded() = 0;
    virtual bool Load() = 0;
    virtual bool Reset() = 0;
    virtual unsigned int GetColumnCount() = 0;
    virtual int vf14() = 0;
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

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace Gff4 {

}

namespace std {
template<class T> struct vector {
    int alloc;
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    static T s_default2;
    __forceinline unsigned size() const { return _Myfirst == 0 ? 0 : _Mylast - _Myfirst; }
    __forceinline T& _At(unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(_Myfirst + n);
    }
    __forceinline T& operator[](unsigned int n) {
        if (n < size()) return _At(n);
        return s_default2;
    }
};
}

class G2DA : public C2DASource {
public:
    __forceinline int GetRowCount() { return vf14(); }
    bool GetRowStruct(int rowIndex, Gff4::StructReader* out);
};

class M2DA : public C2DASource {
public:
    virtual ~M2DA();
    virtual bool IsLoaded();
    virtual bool Load();
    virtual bool Reset();
    virtual unsigned int GetColumnCount();
    virtual int vf14();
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

    bool MergePart(G2DA* g2da);
    int InsertRowForId(int rowId);

    int pad4[7];
    std::vector<Gff4::StructReader> unk20;
    int pad30[4];
    int unk40;
    int unk44;
    unsigned char unk48;
};

// FUNCTION: 0x004ECA10
bool M2DA::MergePart(G2DA* g2da)
{
    if (g2da == 0) {
        return false;
    }
    int idColumn = g2da->FindColumn(0x66fbc936);
    if (idColumn == 0) {
        for (int row = 0; row < g2da->GetRowCount(); ++row) {
            int rowId;
            if (g2da->GetIntByIndices(row, idColumn, &rowId) == true) {
                int mergedRow = InsertRowForId(rowId);
                if (mergedRow != -1) {
                    g2da->GetRowStruct(row, &unk20[mergedRow]);
                }
            }
        }

        unk44 = unk20.size();
        if (unk40 == 0) {
            unk40 = g2da->GetColumnCount();
        }
        if (unk40 > 0 && unk44 > 0) {
            unk48 = 1;
        }
        return true;
    }
    return false;
}

