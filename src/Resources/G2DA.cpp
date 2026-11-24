#include "../../include/G2DA.h"
#include "Gff4/StructReader.h"
#include "Gff4/ImageView.h"

#include "Stub.h"
inline Resources::Resources() { reinterpret_cast<Stub*>(this)->ClearDword_0x0(); }

namespace Gff4 {
struct FieldDesc { int unk0; union { unsigned short unk4; unsigned short size4; }; unsigned short unk6; union { unsigned int unk8; int offset8; }; };
class ListReader { public: union { const char* dataPtr; int* listPtr; char* listData; }; const char* image; unsigned int imageSize; union { unsigned int elemSize, flag, stride, field, itemSize; }; __forceinline int* Set(int* p, const char* i, int size, unsigned elem) { listPtr=p; image=i; imageSize=size; elemSize=elem; return p; } __forceinline unsigned int GetCount() { if (listPtr) return *listPtr; return 0; } StructReader GetStructElement(unsigned int); void GetStructElement(StructReader*, unsigned int); };
}

// VC8 passes the result string in the first, hidden stack argument.
typedef ECBase::ECString (Gff4::StructReader::*ReadStringValue)(unsigned int, const ECBase::ECString&);
extern unsigned int DAT_00AF046C;

// From src/Resources/0x004ECDD0_G2DA_FreeImage.cpp
// FUNCTION: 0x004ECDD0
void G2DA::FreeImage()
{
    void* p = imageData;
    unk4 = 0;
    if (p != 0) {
        ::operator delete(p);
    }
    imageData = 0;
    unk30 = 0;
    unk2C = 0;
}

// From src/Resources/0x004ECE00_G2DA_Release.cpp
// FUNCTION: 0x004ECE00
void G2DA::Release()
{
    void* p = imageData;
    if (p != 0) {
        ::operator delete(p);
        imageData = 0;
    }
    res24.Release();
    unk4 = 0;
    unk30 = 0;
    unk2C = 0;
}

// From src/Resources/0x004ECE30_G2DA_FindRowAndColumn.cpp
// FUNCTION: 0x004ECE30
int G2DA::FindRowAndColumn(int rowId, unsigned int columnHash, int* outRow, int* outColumn)
{
    *outRow = FindRow(rowId);
    *outColumn = FindColumn(columnHash);
    if (*outRow != -1 && *outColumn != -1) {
        return 1;
    }
    return 0;
}

// From src/Resources/0x004ECE80_G2DA_GetCellTypeByRowId.cpp
// FUNCTION: 0x004ECE80
bool G2DA::GetCellTypeByRowId(int rowId, unsigned int columnHash, int* out)
{
    int row;
    int col;
    if ((unsigned char)FindRowAndColumn(rowId, columnHash, &row, &col)) {
        return GetCellTypeByIndices(row, col, out);
    }
    return false;
}

// From src/Resources/0x004ECED0_G2DA_G2DA.cpp
// FUNCTION: 0x004ECED0
G2DA::G2DA(const ECBase::ECString& name)
{
    imageData = 0;
    FreeImage();
    this->name = name;
}

// From src/Resources/0x004ECF60_G2DA_IsLoaded.cpp
// FUNCTION: 0x004ECF60
bool G2DA::IsLoaded()
{
    return unk4;
}

// From src/Resources/0x004ECF70_G2DA_GetColumnCount.cpp
// FUNCTION: 0x004ECF70
unsigned int G2DA::GetColumnCount()
{
    return unk2C;
}

// From src/Resources/0x004ECF80_G2DA_G2DA.cpp
// FUNCTION: 0x004ECF80
G2DA::~G2DA()
{
    Release();
}

// From src/Resources/0x004ECFF0_G2DA_Reset.cpp
// FUNCTION: 0x004ECFF0
bool G2DA::Reset()
{
    Release();
    return true;
}

// From src/Resources/0x004ED000_G2DA_GetStringByRowId.cpp
// FUNCTION: 0x004ED000
bool G2DA::GetStringByRowId(int rowId, unsigned int columnHash, void* out)
{
    if ((unsigned char)FindRowAndColumn(rowId, columnHash, &rowId, (int*)&columnHash)) {
        return ((C2DASource*)this)->GetStringByIndices(rowId, (int)columnHash, (ECBase::ECString*)out);
    }
    return false;
}

// From src/Resources/0x004ED050_G2DA_GetFloatByRowId.cpp
// FUNCTION: 0x004ED050
bool G2DA::GetFloatByRowId(int rowId, unsigned int columnHash, float* out)
{
    if ((unsigned char)FindRowAndColumn(rowId, columnHash, &rowId, (int*)&columnHash)) {
        return GetFloatByIndices(rowId, (int)columnHash, out);
    }
    return false;
}

// From src/Resources/0x004ED0A0_G2DA_GetIntByRowId.cpp
// FUNCTION: 0x004ED0A0
bool G2DA::GetIntByRowId(int rowId, unsigned int columnHash, int* out)
{
    if ((unsigned char)FindRowAndColumn(rowId, columnHash, &rowId, (int*)&columnHash)) {
        return GetIntByIndices(rowId, columnHash, out);
    }
    return false;
}

// From src/Resources/0x004ED0F0_G2DA_GetBoolByRowId.cpp
// FUNCTION: 0x004ED0F0
bool G2DA::GetBoolByRowId(int rowId, unsigned int columnHash, unsigned char* out)
{
    bool found = (unsigned char)FindRowAndColumn(rowId, columnHash, &rowId, (int*)&columnHash);
    if (found) {
        return GetBoolByIndices(rowId, (int)columnHash, out);
    }
    return false;
}

// From src/Resources/0x004ED160_G2DA_FindColumn.cpp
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
        lr.Set((int*)((char*)sr.image + off + *(int*)((char*)sr.image + 0x18)), (char*)sr.image, sr.imageSize, *(unsigned short*)((char*)f + 4));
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

// From src/Resources/0x004ED250_G2DA_FindRow.cpp
// FUNCTION: 0x004ED250
int G2DA::FindRow(int rowId)
{
    Gff4::ListReader lr;
    Gff4::StructReader sr;
    ((Gff4::ImageView*)imageData)->GetRootStructReader(&sr);
    void* f;
    {
        Gff4::StructReader buf;
        f = sr.GetTemplateView(&buf)->FindFieldById(0x2713);
    }
    int off;
    if (f != 0 && (off = *(int*)((char*)sr.dataPtr + *(int*)((char*)f + 8))) != -1) {
        lr.Set((int*)((char*)sr.image + off + *(int*)((char*)sr.image + 0x18)), (char*)sr.image, sr.imageSize, *(unsigned short*)((char*)f + 4));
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
        void* f2 = row.GetTemplateView(buf2)->FindFieldById(0x2715);
        if ((int)row.ReadDword(f2, &value) == rowId)
            return i;
    }
    }
    return -1;
}

// From src/Resources/0x004ED340_G2DA_Load.cpp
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

// From src/Resources/0x004ED4E0_G2DA_GetStringByIndices.cpp
// FUNCTION: 0x004ED4E0
bool G2DA::GetStringByIndices(int rowIndex, int columnIndex, void* out)
{
    unsigned int listOffset;
    unsigned int fieldOffset;
    Gff4::StructReader root = imageData->GetRootStructReader();
    const Gff4::FieldDesc* field = reinterpret_cast<Gff4::FieldDesc*>(root.GetTemplateView().FindFieldById(0x2713));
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

        const char* base = (char*)root.image;
        unsigned int dataOffset = *reinterpret_cast<const unsigned int*>(base + 0x18);
        list.dataPtr = base + dataOffset + listOffset;
        list.image = (char*)root.image;
        list.imageSize = root.imageSize;
        list.elemSize = elemSize;
    }
    Gff4::StructReader row = list.GetStructElement(rowIndex);
    *static_cast<ECBase::ECString*>(out) = (row.*reinterpret_cast<ReadStringValue>(&Gff4::StructReader::ReadWStringById))(columnIndex + 0x2715, ECBase::ECString());
    return true;
}

// From src/Resources/0x004ED620_G2DA_GetFloatByIndices.cpp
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
        list.image = (char*)root.image;
        list.imageSize = root.imageSize;
        list.flag = flag;
    }
    Gff4::StructReader row = list.GetStructElement(rowIndex);
    *(float*)&rowIndex = 0.0f;
    void* f2 = row.GetTemplateView(tv)->FindFieldById(columnIndex + 0x2715);
    *out = row.ReadFloat(f2, (float*)&rowIndex);
    return true;
}

// From src/Resources/0x004ED6F0_G2DA_GetIntByIndices.cpp
// FUNCTION: 0x004ED6F0
bool G2DA::GetIntByIndices(int rowIndex, int columnIndex, int* out)
{
    Gff4::StructReader root;
    int tv[4];
    ((Gff4::ImageView*)imageData)->GetRootStructReader(&root);
    Gff4::FieldDesc* f = reinterpret_cast<Gff4::FieldDesc*>(((Gff4::TemplateView*)root.GetTemplateView(tv))->FindFieldById(0x2713));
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
        list.image = (char*)img;
        list.imageSize = root.imageSize;
        list.stride = stride;
    }
    Gff4::StructReader item = list.GetStructElement(rowIndex);
    unsigned int col = columnIndex + 0x2715;
    rowIndex = 0;
    Gff4::FieldDesc* f2 = reinterpret_cast<Gff4::FieldDesc*>(((Gff4::TemplateView*)item.GetTemplateView(tv))->FindFieldById(col));
    int v = item.ReadDword(f2, (unsigned int*)&rowIndex);
    *out = v;
    return true;
}

// From src/Resources/0x004ED7C0_G2DA_GetBoolByIndices.cpp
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
        int img = (int)root.image;
        int ds = img + iVar1 + *(int*)(img + 0x18);
        list.dataPtr = (char*)ds;
        list.image = (char*)img;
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

// From src/Resources/0x004ED8A0_G2DA_GetRowStruct.cpp
// FUNCTION: 0x004ED8A0
bool G2DA::GetRowStruct(int rowIndex, void* out)
{
    Gff4::ListReader lr;
    Gff4::StructReader sr;
    ((Gff4::ImageView*)imageData)->GetRootStructReader(&sr);
    void* f;
    {
        Gff4::StructReader buf;
        f = ((Gff4::TemplateView*)sr.GetTemplateView(&buf))->FindFieldById(0x2713);
    }
    int off;
    int count;
    if (f != 0 && (off = *(int*)((char*)sr.dataPtr + *(int*)((char*)f + 8))) != -1) {
        lr.Set((int*)((char*)sr.image + off + *(int*)((char*)sr.image + 0x18)), (char*)sr.image, sr.imageSize, *(unsigned short*)((char*)f + 4));
    } else {
        lr.listPtr = 0;
        lr.image = 0;
        lr.imageSize = 0;
        lr.elemSize = 0xffffffff;
    }
    count = lr.GetCount();
    if (count > rowIndex) {
        *(Gff4::StructReader*)out = lr.GetStructElement(rowIndex);
        return true;
    }
    return false;
}

// From src/Resources/0x004ED970_G2DA_GetCellTypeByIndices.cpp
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
            list.image = (char*)root.image;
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
        list.image = (char*)root.image;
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

// From src/Resources/0x004EDBA0_G2DA_NumberRows.cpp
// FUNCTION: 0x004EDBA0
bool G2DA::NumberRows(unsigned int first)
{
    unsigned int next;
    Gff4::ListReader lr;
    Gff4::StructReader sr;
    ((Gff4::ImageView*)imageData)->GetRootStructReader(&sr);
    void* f;
    {
        Gff4::StructReader buf;
        f = ((Gff4::TemplateView*)sr.GetTemplateView(&buf))->FindFieldById(0x2713);
    }
    int off;
    if (f != 0 && (off = *(int*)((char*)sr.dataPtr + *(int*)((char*)f + 8))) != -1) {
        lr.Set((int*)((char*)sr.image + off + *(int*)((char*)sr.image + 0x18)), (char*)sr.image, sr.imageSize, *(unsigned short*)((char*)f + 4));
    } else {
        lr.listPtr = 0;
        lr.image = 0;
        lr.imageSize = 0;
        lr.elemSize = 0xffffffff;
    }
    unsigned int count = lr.GetCount();
    next = first;
    unsigned int i = 0;
    for (; i < count; i++) {
        Gff4::StructReader row = lr.GetStructElement(i);
        Gff4::StructReader buf2;
        void* f2 = ((Gff4::TemplateView*)row.GetTemplateView(&buf2))->FindFieldById(0x2715);
        if (f2 != 0) {
            unsigned int* p = (unsigned int*)(*(int*)((char*)f2 + 8) + (char*)row.dataPtr);
            if (p != 0) {
                *p = next;
                next++;
            }
        }
    }
    return true;
}

// The out-of-line copy of C2DASource's inline destructor: the unwind funclets of the derived constructors jump to it
// (0x00A7C873, 0x00A7C8C3, 0x00A7C913, 0x00A7C953).
// FUNCTION: 0x004EBD50 C2DASource::~C2DASource
