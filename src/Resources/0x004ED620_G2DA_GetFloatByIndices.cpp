namespace Gff4 {
class TemplateView {
public:
    void* FindFieldById(unsigned int fieldId);
};
class StructReader {
public:
    void* image;
    unsigned int imageSize;
    int unk8;
    void* dataPtr;
    TemplateView* GetTemplateView(void* out);
    float ReadFloat(void* field, float* defaultValue);
};
class ListReader {
public:
    void* dataPtr;
    void* image;
    unsigned int imageSize;
    unsigned int flag;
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
    void FreeImage();
    void Release();
    unsigned char unk4;
    char pad5[0x23];
    Gff4::ImageView* imageData;   // +0x28
    int unk2C;
    int unk30;
};

// FUNCTION: 0x004ED620
bool G2DA::GetFloatByIndices(int rowIndex, int columnIndex, float* out)
{
    Gff4::ListReader list;
    Gff4::StructReader root;
    imageData->GetRootStructReader(&root);
    int tv[4];
    void* field = root.GetTemplateView(tv)->FindFieldById(0x2713);
    int v = 0;
    if (field != 0) {
        int off = *(int*)((char*)field + 8);
        char* base = (char*)root.dataPtr;
        v = *(int*)(base + off);
    }
    if (field == 0 || v == -1) {
        list.dataPtr = 0;
        list.image = 0;
        list.imageSize = 0;
        list.flag = 0xffffffff;
    } else {
        unsigned int flag = *(unsigned short*)((char*)field + 4);
        list.dataPtr = (char*)root.image + *(int*)((char*)root.image + 0x18) + v;
        list.image = root.image;
        list.imageSize = root.imageSize;
        list.flag = flag;
    }
    Gff4::StructReader row = list.GetStructElement(rowIndex);
    *(float*)&rowIndex = 0.0f;
    void* f2 = row.GetTemplateView(tv)->FindFieldById(columnIndex + 0x2715);
    *out = row.ReadFloat(f2, (float*)&rowIndex);
    return true;
}
