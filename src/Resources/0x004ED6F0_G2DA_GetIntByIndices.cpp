namespace Gff4 {
class FieldDesc {
public:
    int unk0;
    unsigned short size4;
    unsigned short unk6;
    int offset8;
};

class TemplateView {
public:
    FieldDesc* FindFieldById(unsigned int fieldId);
};

class StructReader {
public:
    void* GetTemplateView(void* out);
    void* image;
    unsigned int imageSize;
    int unk8;
    char* dataPtr;
    int ReadDword(FieldDesc* field, unsigned int* out);
};

class ListReader {
public:
    StructReader GetStructElement(unsigned int index);
    char* listData;
    unsigned char* image;
    unsigned int imageSize;
    unsigned int stride;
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
    void FreeImage();
    void Release();
    unsigned char unk4;
    char pad5[0x1f];
    int unk24;
    void* imageData;   // +0x28
    int unk2C;
    int unk30;
};

// FUNCTION: 0x004ED6F0
bool G2DA::GetIntByIndices(int rowIndex, int columnIndex, int* out)
{
    Gff4::StructReader root;
    int tv[4];
    ((Gff4::ImageView*)imageData)->GetRootStructReader(&root);
    Gff4::FieldDesc* f = ((Gff4::TemplateView*)root.GetTemplateView(tv))->FindFieldById(0x2713);
    Gff4::ListReader list;
    int value;
    if (f == 0 || (value = *(int*)(root.dataPtr + f->offset8)) == -1) {
        list.listData = 0;
        list.image = 0;
        list.imageSize = 0;
        list.stride = 0xffffffff;
    } else {
        unsigned int stride = f->size4;
        unsigned char* img = (unsigned char*)root.image;
        list.listData = (char*)img + value + *(int*)(img + 0x18);
        list.image = img;
        list.imageSize = root.imageSize;
        list.stride = stride;
    }
    Gff4::StructReader item = list.GetStructElement(rowIndex);
    unsigned int col = columnIndex + 0x2715;
    rowIndex = 0;
    Gff4::FieldDesc* f2 = ((Gff4::TemplateView*)item.GetTemplateView(tv))->FindFieldById(col);
    int v = item.ReadDword(f2, (unsigned int*)&rowIndex);
    *out = v;
    return true;
}
