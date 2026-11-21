#pragma once
namespace std { class wstring { public: int pad[7]; wstring(); ~wstring(); wstring& operator=(const wstring&); }; }


class C2DASource {
public:
    virtual ~C2DASource() {}  // slot 0, 0x004EBD60
    virtual bool IsLoaded() = 0;
    virtual bool Load() = 0;
    virtual bool Reset() = 0;
    virtual int GetColumnCount() = 0;
    virtual void vf14() = 0;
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



class Stub { public: void* ClearDword_0x0(); };
class Resource;
class Resources { public: Resources() { reinterpret_cast<Stub*>(this)->ClearDword_0x0(); } ~Resources(); Resource* resource; static Resources Find(void*, unsigned int); Resources& operator=(const Resources&); int Size(); void* Data(); void Release(); };
namespace Gff4 {
struct FieldDesc { int unk0; union { unsigned short unk4; unsigned short size4; }; unsigned short unk6; union { unsigned int unk8; int offset8; }; };
class TemplateView { public: unsigned int pad0[4]; FieldDesc* FindFieldById(unsigned int); };
class StructReader { public: const char* image; unsigned int imageSize; int unk8; const char* dataPtr; TemplateView* GetTemplateView(void*); TemplateView GetTemplateView(); unsigned int ReadDword(void*, unsigned int*); float ReadFloat(void*, float*); unsigned char ReadByte(void*, unsigned char*); std::wstring ReadWStringById(unsigned int, const std::wstring&); void* ReadListById(void*, unsigned int); };
class ListReader { public: union { const char* dataPtr; int* listPtr; char* listData; }; const char* image; unsigned int imageSize; union { unsigned int elemSize, flag, stride, field, itemSize; }; __forceinline int* Set(int* p, const char* i, int size, unsigned elem) { listPtr=p; image=i; imageSize=size; elemSize=elem; return p; } __forceinline unsigned int GetCount() { if (listPtr) return *listPtr; return 0; } StructReader GetStructElement(unsigned int); void GetStructElement(StructReader*, unsigned int); };
class ImageView { public: void* GetRootStructReader(void*); StructReader GetRootStructReader(); unsigned char* data; unsigned int size; ImageView(void* p,unsigned int n) { data=(unsigned char*)p; size=n; } };
}
class G2DA : public C2DASource {
public:
    virtual ~G2DA();  // slot 0, 0x004ED140
    virtual bool IsLoaded();
    virtual bool Load();
    virtual bool Reset();  // override slot 3, matched, 0x004ECFF0
    virtual int GetColumnCount();  // override slot 4, matched, 0x004ECF70
    virtual void vf14();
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
    bool unk4; char pad5[3]; std::wstring name; Resources res24; Gff4::ImageView* imageData; int unk2C; int unk30;
};
