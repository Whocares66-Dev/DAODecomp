namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    wstring& operator=(const wstring& rhs);
    int pad[7];
};
}

namespace Gff4 {
struct FieldDesc {
    int unk0;
    unsigned short unk4;
    unsigned short unk6;
    unsigned int unk8;
};

class TemplateView {
public:
    unsigned int pad0[4];
    FieldDesc* FindFieldById(unsigned int fieldId);
};

class StructReader {
public:
    const char* image;      // +0x0
    unsigned int imageSize;  // +0x4
    unsigned int unk8;       // +0x8
    const char* dataPtr;    // +0xc
    TemplateView GetTemplateView();
    std::wstring ReadWStringById(unsigned int fieldId, const std::wstring& defaultText);
};

class ListReader {
public:
    const char* dataPtr;      // +0x0
    const char* image;      // +0x4
    unsigned int imageSize;  // +0x8
    unsigned int elemSize;      // +0xc
    StructReader GetStructElement(unsigned int index);
};

class ImageView {
public:
    StructReader GetRootStructReader();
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
    virtual bool GetStringByIndices(int rowIndex, int columnIndex, std::wstring* out);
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
    Gff4::ImageView* imageData;   // +0x28
    int unk2C;
    int unk30;
};

// FUNCTION: 0x004ED4E0
bool G2DA::GetStringByIndices(int rowIndex, int columnIndex, std::wstring* out)
{
    unsigned int listOffset;
    unsigned int fieldOffset;
    Gff4::StructReader root = imageData->GetRootStructReader();
    const Gff4::FieldDesc* field = root.GetTemplateView().FindFieldById(0x2713);
    Gff4::ListReader list;
    const char* data = root.dataPtr;
    if (field == 0 || (fieldOffset = field->unk8,
                       listOffset = *reinterpret_cast<const unsigned int*>(fieldOffset + data)) == 0xffffffffu) {
        list.dataPtr = 0;
        list.image = 0;
        list.imageSize = 0;
        list.elemSize = 0xffffffff;
    } else {
        unsigned int elemSize = field->unk4;

        const char* base = root.image;
        unsigned int dataOffset = *reinterpret_cast<const unsigned int*>(base + 0x18);
        list.dataPtr = base + dataOffset + listOffset;
        list.image = root.image;
        list.imageSize = root.imageSize;
        list.elemSize = elemSize;
    }
    Gff4::StructReader row = list.GetStructElement(rowIndex);
    *out = row.ReadWStringById(columnIndex + 0x2715, std::wstring());
    return true;
}
