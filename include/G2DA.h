#pragma once
namespace Gff4 { class StructReader; class ImageView; }
#ifndef DAO_G2DA_EXTERNAL_WSTRING
namespace std {
struct wstring {
    int pad[7];
    wstring();
    wstring(const wchar_t*);
    wstring(const wstring&);
    ~wstring();
    void append(const wchar_t*);
    wstring& operator=(const wstring&);
};
}
#endif

class C2DASource {
public:
    virtual ~C2DASource() {}  // slot 0, 0x004EBD60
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
    virtual bool GetStringByIndices(int rowIndex, int columnIndex, std::wstring* out) = 0;
    virtual bool GetFloatByIndices(int rowIndex, int columnIndex, float* out) = 0;
    virtual bool GetIntByIndices(int rowIndex, int columnIndex, int* out) = 0;
    virtual bool GetBoolByIndices(int rowIndex, int columnIndex, unsigned char* out) = 0;
    virtual bool GetStringByRowIndex(unsigned int rowIndex, unsigned int columnHash, void* out) = 0;
    virtual bool GetFloatByRowIndex(unsigned int rowIndex, unsigned int columnHash, void* out) = 0;
    virtual bool GetIntByRowIndex(int rowIndex, unsigned int columnHash, int* out) = 0;
    virtual bool GetBoolByRowIndex(int rowIndex, unsigned int columnHash, unsigned char* out) = 0;
    virtual bool GetCellTypeByRowId(int rowId, unsigned int columnHash, int* out) = 0;
    virtual bool GetCellTypeByIndices(int rowIndex, int columnIndex, int* out) = 0;
    bool FindRowAndColumn(unsigned int rowId, unsigned int columnHash, int* rowIndex, int* columnIndex);
};


class Resource;
class Resources {
public:
    Resources();
    ~Resources();
    Resource* resource;
    static Resources Find(void*, unsigned int);
    Resources& operator=(const Resources&);
    int Size();
    void* Data();
    void Release();
};
class G2DA : public C2DASource {
public:
    virtual ~G2DA();  // slot 0, 0x004ED140
    virtual bool IsLoaded();
    virtual bool Load();
    virtual bool Reset();  // override slot 3, matched, 0x004ECFF0
    virtual unsigned int GetColumnCount();  // override slot 4, matched, 0x004ECF70
    virtual int vf14();
    virtual int FindColumn(unsigned int columnHash);
    virtual int FindRow(int rowId);
    virtual bool GetStringByRowId(int rowId, unsigned int columnHash, void* out);
    virtual bool GetFloatByRowId(int rowId, unsigned int columnHash, float* out);
    virtual bool GetIntByRowId(int rowId, unsigned int columnHash, int* out);
    virtual bool GetBoolByRowId(int rowId, unsigned int columnHash, unsigned char* out);
    virtual bool GetStringByIndices(int rowIndex, int columnIndex, std::wstring* out);  // override slot 12, matched, 0x004ED4E0
    virtual bool GetFloatByIndices(int rowIndex, int columnIndex, float* out);
    virtual bool GetIntByIndices(int rowIndex, int columnIndex, int* out);
    virtual bool GetBoolByIndices(int rowIndex, int columnIndex, unsigned char* out);
    virtual bool GetStringByRowIndex(unsigned int rowIndex, unsigned int columnHash, void* out);
    virtual bool GetFloatByRowIndex(unsigned int rowIndex, unsigned int columnHash, void* out);
    virtual bool GetIntByRowIndex(int rowIndex, unsigned int columnHash, int* out);
    virtual bool GetBoolByRowIndex(int rowIndex, unsigned int columnHash, unsigned char* out);
    virtual bool GetCellTypeByRowId(int rowId, unsigned int columnHash, int* out);
    virtual bool GetCellTypeByIndices(int rowIndex, int columnIndex, int* out);
    void FreeImage();
    void Release();
    int FindRowAndColumn(int rowId, unsigned int columnHash, int* outRow, int* outColumn);
    G2DA(const std::wstring& name);
    bool GetRowStruct(int rowIndex, void* out);
    bool NumberRows(unsigned int first);
    __forceinline int GetRowCount() { return vf14(); }
    bool unk4; char pad5[3]; std::wstring name; Resources res24; Gff4::ImageView* imageData; int unk2C; int unk30;
};
