class ECMemory {
public:
    static void operator_delete(void* p);
};

extern unsigned int DAT_00AF046C;
class Resource;
namespace std { struct wstring { int pad[7]; }; }

namespace Gff4 {
class StructReader {
public:
    int pad[4];
    void* ReadListById(void* out, unsigned int fieldId);
};

class ImageView {
public:
    void* GetRootStructReader(void* out);
    unsigned char* data;
    unsigned int size;
    ImageView(void* p, unsigned int n) { data = (unsigned char*)p; size = n; }
};
}

class Resources {
public:
    Resource* resource;
    ~Resources();
    static Resources Find(void* key, unsigned int type);
    Resources& operator=(const Resources& other);
    int Size();
    void* Data();
    void Release();
};

void* operator_new(unsigned int size);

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
    char pad5[3];
    std::wstring name;
    Resources res24;   // +0x24
    Gff4::ImageView* imageData;   // +0x28
    int unk2C;
    int unk30;
};

// FUNCTION: 0x004ED340
bool G2DA::Load()
{
    Gff4::StructReader root;
    Gff4::ImageView* view;
    int list2[4];
    int list1[4];
    if (unk4 == 1) return true;
    {
        if (res24.resource == 0) {
            res24 = Resources::Find(&name, DAT_00AF046C);
            if (res24.resource == 0) {
                return false;
            }
        }
        view = new Gff4::ImageView(res24.Data(), res24.Size());
        imageData = view;
        if (view == 0 || view->data == 0 || view->size <= 0x1c ||
            *(int*)view->data != 0x20464647 || ((int*)view->data)[1] != 0x302e3456) {
            res24.Release();
            return false;
        }
        view->GetRootStructReader(&root);
        root.ReadListById(list1, 0x2713);
        root.ReadListById(list2, 0x2712);
        unk30 = list1[0] ? *(int*)list1[0] : 0;
        unk2C = list2[0] ? *(int*)list2[0] : 0;
        unk4 = 1;
        return true;
    }
    return true;
}

