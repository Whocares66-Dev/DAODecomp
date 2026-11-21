#include "C2DASource.h"  // verified class header (tools/adopt.py)


class G2DA : public C2DASource {
public:
    virtual ~G2DA();
    virtual bool IsLoaded();
    virtual bool Load();
    virtual bool Reset();
    virtual unsigned int GetColumnCount();
    virtual void vf14();
    virtual int FindColumn(unsigned int columnHash);
    virtual int FindRow(int rowId);
    virtual bool GetStringByRowId(int rowId, unsigned int columnHash, void* out);
    virtual bool GetFloatByRowId(int rowId, unsigned int columnHash, float* out);
    virtual bool GetIntByRowId(int rowId, unsigned int columnHash, int* out);
    virtual bool GetBoolByRowId(int rowId, unsigned int columnHash, unsigned char* out);
    virtual bool GetStringByIndices(int rowIndex, int columnIndex, void* out);
    virtual bool GetFloatByIndices(int rowIndex, int columnIndex, float* out);
    virtual bool GetIntByIndices(int rowIndex, int columnIndex, int* out);
    virtual bool GetBoolByIndices(int rowIndex, int columnIndex, unsigned char* out);
    virtual bool GetStringByRowIndex(unsigned int rowIndex, unsigned int columnHash, void* out);
    virtual bool GetFloatByRowIndex(unsigned int rowIndex, unsigned int columnHash, void* out);
    virtual bool GetIntByRowIndex(int rowIndex, unsigned int columnHash, int* out);
    virtual bool GetBoolByRowIndex(int rowIndex, unsigned int columnHash, unsigned char* out);
    virtual bool GetCellTypeByRowId(int rowId, unsigned int columnHash, int* out);
    virtual bool GetCellTypeByIndices(int rowIndex, int columnIndex, int* out);
    bool FindRowAndColumn(int rowId, unsigned int columnHash, int* outRow, int* outColumn);
    void FreeImage();
    void Release();
    unsigned char unk4;
    char pad5[0x23];
    void* imageData;   // +0x28
    int unk2C;
    int unk30;
};

// FUNCTION: 0x004ED0A0
bool G2DA::GetIntByRowId(int rowId, unsigned int columnHash, int* out)
{
    if (FindRowAndColumn(rowId, columnHash, &rowId, (int*)&columnHash)) {
        return GetIntByIndices(rowId, columnHash, out);
    }
    return false;
}
