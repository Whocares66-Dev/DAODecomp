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
    void* image;
    unsigned int imageSize;
    int unk8;
    void* dataPtr;
    void* GetTemplateView(void* out);
    unsigned char ReadByte(void* field, unsigned char* defaultValue);
};
class ListReader {
public:
    void* dataPtr;
    void* image;
    unsigned int imageSize;
    unsigned int itemSize;
    void GetStructElement(StructReader* out, unsigned int index);
};
}

class ECMemory {
public:
    static void operator_delete(void* p);
};

class Resources {
public:
    int unk0;
    void Release();
};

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
    char pad5[0x1f];
    Resources res24;   // +0x24
    void* imageData;   // +0x28
    int unk2C;
    int unk30;
};

// FUNCTION: 0x004ED970
bool G2DA::GetCellTypeByIndices(int rowIndex, int columnIndex, int* out)
{
    Gff4::ListReader list;
    Gff4::StructReader root;
    Gff4::StructReader row;
    int viewBuf[4];
    ((Gff4::ImageView*)imageData)->GetRootStructReader(&root);
    int* hdr = *(int**)imageData;
    if (hdr[4] == 0x322e3056) {
        void* field = ((Gff4::TemplateView*)root.GetTemplateView(viewBuf))->FindFieldById(0x2712);
        int idx;
        if (field == 0 || (idx = *(int*)((char*)root.dataPtr + *(int*)((char*)field + 8))) == -1) {
            list.dataPtr = 0;
            list.image = 0;
            list.imageSize = 0;
            list.itemSize = 0xffffffff;
        } else {
            unsigned int sz = *(unsigned short*)((char*)field + 4);
            list.dataPtr = (char*)(*(int*)((char*)root.image + 0x18) + (int)root.image + idx);
            list.image = root.image;
            list.imageSize = root.imageSize;
            list.itemSize = sz;
        }
        list.GetStructElement(&row, columnIndex);
        *(unsigned char*)&columnIndex = 0;
        void* f2 = ((Gff4::TemplateView*)row.GetTemplateView(viewBuf))->FindFieldById(0x2af7);
        unsigned char b = row.ReadByte(f2, (unsigned char*)&columnIndex);
        *out = b;
        return true;
    }
    void* field3 = ((Gff4::TemplateView*)root.GetTemplateView(viewBuf))->FindFieldById(0x2713);
    int idx3;
    if (field3 == 0 || (idx3 = *(int*)((char*)root.dataPtr + *(int*)((char*)field3 + 8))) == -1) {
        list.dataPtr = 0;
        list.image = 0;
        list.imageSize = 0;
        list.itemSize = 0xffffffff;
    } else {
        unsigned int sz3 = *(unsigned short*)((char*)field3 + 4);
        list.dataPtr = (char*)(*(int*)((char*)root.image + 0x18) + idx3 + (int)root.image);
        list.image = root.image;
        list.imageSize = root.imageSize;
        list.itemSize = sz3;
    }
    list.GetStructElement(&row, rowIndex);
    void* f4;
    if (row.dataPtr == 0) goto fail;
    f4 = ((Gff4::TemplateView*)row.GetTemplateView(viewBuf))->FindFieldById(columnIndex + 0x2715);
    if (f4 == 0) {
    fail:
        return false;
    }
    {
            bool result = true;
            switch (*(int*)((char*)f4 + 4)) {
            case 0xe:
                *out = 0;
                break;
            case 5:
                *out = 1;
                break;
            case 8:
                *out = 2;
                break;
            case 0:
                *out = 3;
                break;
            default:
                result = false;
                break;
            }
            return result;
    }
}
