// Candidate for 0x004EBE70 M2DA::GetBoolByRowId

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
    bool FindRowAndColumn(unsigned int rowId, unsigned int columnHash, int* rowIndex, int* columnIndex);
};

class M2DA : public C2DASource {
public:
    int pad0[0x10];
    int unk40;
    int unk44;
    unsigned char unk48;
    bool GetBoolByRowId(int rowId, unsigned int columnHash, unsigned char* out);
};

// FUNCTION: 0x004EBE70
bool M2DA::GetBoolByRowId(int rowId, unsigned int columnHash, unsigned char* out)
{
    if (FindRowAndColumn(rowId, columnHash, &rowId, (int*)&columnHash)) {
        return GetBoolByIndices(rowId, columnHash, out);
    }
    return false;
}
