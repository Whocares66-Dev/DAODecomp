namespace Gff4 {
class ImageView {
public:
    void* GetRootStructReader(void* out);
};

class TemplateView {
public:
    void* FindFieldById(unsigned int fieldId);
};

class StructReader {
public:
    void* GetTemplateView(void* out);
    unsigned char ReadByte(void* field, unsigned char* defaultValue);
    int image;
    unsigned int imageSize;
    int unk8;
    int dataPtr;
};

class ListReader {
public:
    StructReader GetStructElement(unsigned int index);
    int dataPtr;
    int image;
    unsigned int imageSize;
    unsigned int field;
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

// FUNCTION: 0x004ED7C0
bool G2DA::GetBoolByIndices(int rowIndex, int columnIndex, unsigned char* out)
{
    Gff4::ListReader list;
    Gff4::StructReader root;
    int tmp[4];
    int iVar1;

    ((Gff4::ImageView*)imageData)->GetRootStructReader(&root);
    void* fv = ((Gff4::TemplateView*)root.GetTemplateView(tmp))->FindFieldById(0x2713);
    if (fv == 0 || (iVar1 = *(int*)(root.dataPtr + *(int*)((char*)fv + 8))) == -1) {
        list.dataPtr = 0;
        list.image = 0;
        list.imageSize = 0;
        list.field = 0xffffffff;
    } else {
        unsigned int f = *(unsigned short*)((char*)fv + 4);
        int img = root.image;
        int ds = img + iVar1 + *(int*)(img + 0x18);
        list.dataPtr = ds;
        list.image = img;
        list.imageSize = root.imageSize;
        list.field = f;
    }
    Gff4::StructReader row = list.GetStructElement(rowIndex);
    unsigned int col = columnIndex + 0x2715;
    *(unsigned char*)&rowIndex = 0;
    void* fv2 = ((Gff4::TemplateView*)row.GetTemplateView(tmp))->FindFieldById(col);
    unsigned char v = row.ReadByte(fv2, (unsigned char*)&rowIndex);
    *out = v != 0;
    return true;
}
