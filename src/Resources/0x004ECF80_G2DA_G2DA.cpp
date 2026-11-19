namespace std {
class wstring {
public:
    ~wstring();
    int pad[6];
};
}

class Resources {
public:
    ~Resources();
    void Release();
    int unk0;
};

class C2DASource {
public:
    virtual ~C2DASource() {}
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

class G2DA : public C2DASource {
public:
    virtual ~G2DA();
    virtual bool IsLoaded() { return false; }
    virtual bool Load() { return false; }
    virtual bool Reset();
    virtual unsigned int GetColumnCount() { return 0; }
    virtual void vf14() {}
    virtual int FindColumn(unsigned int columnHash) { return 0; }
    virtual int FindRow(int rowId) { return 0; }
    virtual bool GetStringByRowId(int rowId, unsigned int columnHash, void* out) { return false; }
    virtual bool GetFloatByRowId(int rowId, unsigned int columnHash, float* out) { return false; }
    virtual bool GetIntByRowId(int rowId, unsigned int columnHash, int* out) { return false; }
    virtual bool GetBoolByRowId(int rowId, unsigned int columnHash, unsigned char* out) { return false; }
    virtual bool GetStringByIndices(int rowIndex, int columnIndex, void* out) { return false; }
    virtual bool GetFloatByIndices(int rowIndex, int columnIndex, float* out) { return false; }
    virtual bool GetIntByIndices(int rowIndex, int columnIndex, int* out) { return false; }
    virtual bool GetBoolByIndices(int rowIndex, int columnIndex, unsigned char* out) { return false; }
    virtual bool GetStringByRowIndex(unsigned int rowIndex, unsigned int columnHash, void* out) { return false; }
    virtual bool GetFloatByRowIndex(unsigned int rowIndex, unsigned int columnHash, void* out) { return false; }
    virtual bool GetIntByRowIndex(int rowIndex, unsigned int columnHash, int* out) { return false; }
    virtual bool GetBoolByRowIndex(int rowIndex, unsigned int columnHash, unsigned char* out) { return false; }
    virtual bool GetCellTypeByRowId(int rowId, unsigned int columnHash, int* out) { return false; }
    virtual bool GetCellTypeByIndices(int rowIndex, int columnIndex, int* out) { return false; }
    void Release();
    char pad4[4];
    std::wstring name;   // +0x8
    char pad20[4];
    Resources res24;     // +0x24
};

// FUNCTION: 0x004ECF80
G2DA::~G2DA()
{
    Release();
}
