namespace Gff4 {
class TemplateView {
public:
    void* FindFieldById(unsigned int fieldId);
};

class StructReader {
public:
    void* image;        // +0
    int imageSize;      // +4
    int unk8;           // +8
    void* dataPtr;      // +0xc
    TemplateView* GetTemplateView(void* out);
    unsigned int ReadDword(void* field, unsigned int* value);
};

class ListReader {
public:
    int* listPtr;       // +0
    void* image;        // +4
    int imageSize;      // +8
    unsigned int elemSize; // +0xc
    __forceinline int* Set(int* p, void* i, int size, unsigned elem) { listPtr = p; image = i; imageSize = size; elemSize = elem; return p; }
    __forceinline unsigned int GetCount() { if (listPtr) return *listPtr; return 0; }
    StructReader GetStructElement(unsigned int index);
};

class ImageView {
public:
    void* GetRootStructReader(void* out);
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
    bool GetRowStruct(int rowIndex, void* out);
    void FreeImage();
    void Release();
    unsigned char unk4;
    char pad5[0x23];
    void* imageData;   // +0x28
    int unk2C;
    int unk30;
};

// FUNCTION: 0x004ED160
int G2DA::FindColumn(unsigned int columnHash)
{
    Gff4::ListReader lr;
    Gff4::StructReader sr;
    ((Gff4::ImageView*)imageData)->GetRootStructReader(&sr);
    void* f;
    {
        Gff4::StructReader buf;
        f = sr.GetTemplateView(&buf)->FindFieldById(0x2712);
    }
    int off;
    if (f != 0 && (off = *(int*)((char*)sr.dataPtr + *(int*)((char*)f + 8))) != -1) {
        lr.Set((int*)((char*)sr.image + off + *(int*)((char*)sr.image + 0x18)), sr.image, sr.imageSize, *(unsigned short*)((char*)f + 4));
    } else {
        lr.listPtr = 0;
        lr.image = 0;
        lr.imageSize = 0;
        lr.elemSize = 0xffffffff;
    }
    unsigned int count = lr.GetCount();
    unsigned int i = 0;
    if (i < count) {
    unsigned int value = 0;
    for (; i < count; i++) {
        Gff4::StructReader row = lr.GetStructElement(i);
        int buf2[4];
        void* f2 = row.GetTemplateView(buf2)->FindFieldById(0x2711);
        if (row.ReadDword(f2, &value) == columnHash)
            return i;
    }
    }
    return -1;
}
