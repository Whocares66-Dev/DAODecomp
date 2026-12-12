#include "PCH/ResourcesPCH.h"
#include "G2DA.h"
#include "Gff4/Field.h"
#include "Gff4/FieldIds.h"
#include "Gff4/ImageView.h"
#include "Gff4/ListReader.h"
#include "Gff4/StructReader.h"
#include "Gff4/TemplateView.h"
#include <string.h>

// The string reader keeps the two offsets separate until it binds the list.
static inline void SetList(Gff4::ListReader &list, unsigned int dataOffset, unsigned int offset,
                                  Gff4::FileHeader *image, unsigned int size, unsigned int type)
{
    list.base = reinterpret_cast<char *>(image) + dataOffset + offset;
    list.image = image;
    list.imageSize = size;
    list.elementType = type;
}

static inline void ClearList(Gff4::ListReader &list)
{
    list.base = 0;
    list.image = 0;
    list.imageSize = 0;
    list.elementType = 0xffffffff;
}

// Table fields contain a byte offset relative to the GFF data. A missing field
// and a null offset both produce an empty list with no element template.
static inline void ReadTableList(Gff4::ListReader &list, const Gff4::StructReader &root,
                                        const Gff4::Field *field)
{
    if (field)
    {
        unsigned int offset;
        memcpy(&offset, root.dataPtr + field->offset, sizeof(offset));
        if (offset != 0xffffffff)
        {
            unsigned int type = static_cast<unsigned short>(field->typeWord);
            Gff4::FileHeader *image = root.image;
            list.base = image->Data() + offset;
            list.image = image;
            list.imageSize = root.imageSize;
            list.elementType = type;
            return;
        }
    }
    ClearList(list);
}

extern const unsigned int DAT_00AF046C;

// FUNCTION: 0x004ECD50
bool C2DASource::GetIntByRowIndex(int rowIndex, unsigned int columnHash, int *out)
{
    int columnIndex = FindColumn(columnHash);
    if (columnIndex != -1)
        return GetIntByIndices(rowIndex, columnIndex, out);
    return false;
}

// FUNCTION: 0x004ECD90
bool C2DASource::GetBoolByRowIndex(int rowIndex, unsigned int columnHash, unsigned char *out)
{
    int columnIndex = FindColumn(columnHash);
    if (columnIndex != -1)
    {
        return GetBoolByIndices(rowIndex, columnIndex, out);
    }
    return false;
}

// Folded by /OPT:ICF with C2DASource::Get*ByRowIndex.
bool G2DA::GetStringByRowIndex(unsigned int rowIndex, unsigned int columnHash, ECBase::ECString *out)
{
    int columnIndex = FindColumn(columnHash);
    if (columnIndex != -1)
    {
        return GetStringByIndices(rowIndex, columnIndex, out);
    }
    return false;
}

bool G2DA::GetFloatByRowIndex(unsigned int rowIndex, unsigned int columnHash, float *out)
{
    int columnIndex = FindColumn(columnHash);
    if (columnIndex != -1)
    {
        return GetFloatByIndices(rowIndex, columnIndex, out);
    }
    return false;
}

bool G2DA::GetIntByRowIndex(int rowIndex, unsigned int columnHash, int *out)
{
    int columnIndex = FindColumn(columnHash);
    if (columnIndex != -1)
        return GetIntByIndices(rowIndex, columnIndex, out);
    return false;
}

bool G2DA::GetBoolByRowIndex(int rowIndex, unsigned int columnHash, unsigned char *out)
{
    int columnIndex = FindColumn(columnHash);
    if (columnIndex != -1)
    {
        return GetBoolByIndices(rowIndex, columnIndex, out);
    }
    return false;
}

// folded in the exe with 0x004431A0
int G2DA::vf14()
{
    return rowCount;
}

// FUNCTION: 0x004ECDD0
void G2DA::FreeImage()
{
    Gff4::ImageView *view = imageData;
    loaded = false;
    if (view)
        delete view;
    imageData = 0;
    rowCount = 0;
    columnCount = 0;
}

// FUNCTION: 0x004ECE00
void G2DA::Release()
{
    if (imageData)
    {
        delete imageData;
        imageData = 0;
    }
    tableResource.Release();
    loaded = false;
    rowCount = 0;
    columnCount = 0;
}

// FUNCTION: 0x004ECE30
bool G2DA::FindRowAndColumn(int rowId, unsigned int columnHash, int *outRow, unsigned int *outColumn)
{
    *outRow = FindRow(rowId);
    *outColumn = FindColumn(columnHash);
    return *outRow != -1 && *outColumn != -1;
}

// FUNCTION: 0x004ECE80
bool G2DA::GetCellTypeByRowId(int rowId, unsigned int columnHash, int *out)
{
    int row;
    unsigned int column;
    if (FindRowAndColumn(rowId, columnHash, &row, &column))
    {
        return GetCellTypeByIndices(row, column, out);
    }
    return false;
}

// FUNCTION: 0x004ECED0
G2DA::G2DA(const ECBase::ECString &name)
{
    imageData = 0;
    FreeImage();
    this->name = name;
}

// FUNCTION: 0x004ECF60
bool G2DA::IsLoaded()
{
    return loaded;
}

// FUNCTION: 0x004ECF70
unsigned int G2DA::GetColumnCount()
{
    return columnCount;
}

// FUNCTION: 0x004ECF80
G2DA::~G2DA()
{
    Release();
}

// FUNCTION: 0x004ECFF0
bool G2DA::Reset()
{
    Release();
    return true;
}

// FUNCTION: 0x004ED000
bool G2DA::GetStringByRowId(int rowId, unsigned int columnHash, ECBase::ECString *out)
{
    if (FindRowAndColumn(rowId, columnHash, &rowId, &columnHash))
    {
        return GetStringByIndices(rowId, columnHash, out);
    }
    return false;
}

// FUNCTION: 0x004ED050
bool G2DA::GetFloatByRowId(int rowId, unsigned int columnHash, float *out)
{
    if (FindRowAndColumn(rowId, columnHash, &rowId, &columnHash))
    {
        return GetFloatByIndices(rowId, columnHash, out);
    }
    return false;
}

// FUNCTION: 0x004ED0A0
bool G2DA::GetIntByRowId(int rowId, unsigned int columnHash, int *out)
{
    if (FindRowAndColumn(rowId, columnHash, &rowId, &columnHash))
    {
        return GetIntByIndices(rowId, columnHash, out);
    }
    return false;
}

// FUNCTION: 0x004ED0F0
bool G2DA::GetBoolByRowId(int rowId, unsigned int columnHash, unsigned char *out)
{
    if (FindRowAndColumn(rowId, columnHash, &rowId, &columnHash))
    {
        return GetBoolByIndices(rowId, columnHash, out);
    }
    return false;
}

static __forceinline int FindTableEntry(Gff4::ListReader &entries, unsigned int fieldId, unsigned int key)
{
    unsigned int count = ListCount(entries);
    unsigned int i = 0;
    if (i < count)
    {
        unsigned int defaultValue = 0;
        for (; i < count; ++i)
        {
            Gff4::StructReader row = entries.GetStructElement(i);
            Gff4::TemplateView layout;
            Gff4::Field *keyField = row.GetTemplateView(&layout)->FindFieldById(fieldId);
            if (row.ReadDword(keyField, &defaultValue) == key)
                return i;
        }
    }
    return -1;
}

// FUNCTION: 0x004ED160
int G2DA::FindColumn(unsigned int columnHash)
{
    Gff4::ListReader entries;
    Gff4::StructReader root;
    imageData->GetRootStructReader(&root);
    ReadTableList(entries, root, FindField(root, Gff4::FieldId::G2DAColumnList));
    return FindTableEntry(entries, Gff4::FieldId::G2DAColumnHash, columnHash);
}

// FUNCTION: 0x004ED250
int G2DA::FindRow(int rowId)
{
    Gff4::ListReader entries;
    Gff4::StructReader root;
    imageData->GetRootStructReader(&root);
    ReadTableList(entries, root, FindField(root, Gff4::FieldId::G2DARowList));
    return FindTableEntry(entries, Gff4::FieldId::G2DAColumn1, rowId);
}

// FUNCTION: 0x004ED340
bool G2DA::Load()
{
    Gff4::StructReader root;
    Gff4::ImageView *view;
    Gff4::ListReader columns;
    Gff4::ListReader rows;
    if (loaded == true)
        return true;
    if (tableResource.resource == 0)
    {
        tableResource = Resources::Find(name, DAT_00AF046C);
        if (tableResource.resource == 0)
        {
            return false;
        }
    }
    view = new Gff4::ImageView(tableResource.Data(), tableResource.Size());
    imageData = view;
    if (view == 0 || !view->IsValid())
    {
        tableResource.Release();
        return false;
    }
    view->GetRootStructReader(&root);
    root.ReadListById(&rows, Gff4::FieldId::G2DARowList);
    root.ReadListById(&columns, Gff4::FieldId::G2DAColumnList);
    rowCount = ListCount(rows);
    columnCount = ListCount(columns);
    loaded = true;
    return true;
}

// FUNCTION: 0x004ED4E0
bool G2DA::GetStringByIndices(int rowIndex, int columnIndex, ECBase::ECString *out)
{
    unsigned int listOffset;
    Gff4::StructReader root;
    imageData->GetRootStructReader(&root);
    const Gff4::Field *field = root.GetTemplateView().FindFieldById(Gff4::FieldId::G2DARowList);
    Gff4::ListReader list;
    const char *data = root.dataPtr;
    if (field)
    {
        unsigned int fieldOffset = field->offset;
        memcpy(&listOffset, fieldOffset + data, sizeof(listOffset));
    }
    if (field == 0 || listOffset == 0xffffffff)
        ClearList(list);
    else
        SetList(list, root.image->dataOffset, listOffset, root.image, root.imageSize,
                static_cast<unsigned short>(field->typeWord));
    Gff4::StructReader row = list.GetStructElement(rowIndex);
    *out = row.ReadWStringById(columnIndex + Gff4::FieldId::G2DAColumn1, ECBase::ECString());
    return true;
}

// FUNCTION: 0x004ED620
bool G2DA::GetFloatByIndices(int rowIndex, int columnIndex, float *out)
{
    Gff4::ListReader list;
    Gff4::StructReader root;
    imageData->GetRootStructReader(&root);
    Gff4::TemplateView layout;
    Gff4::Field *field = root.GetTemplateView(&layout)->FindFieldById(Gff4::FieldId::G2DARowList);
    ReadTableList(list, root, field);
    Gff4::StructReader row = list.GetStructElement(rowIndex);
    {
        float defaultValue = 0.0f;
        Gff4::Field *cell = row.GetTemplateView(&layout)->FindFieldById(columnIndex + Gff4::FieldId::G2DAColumn1);
        *out = row.ReadFloat(cell, &defaultValue);
    }
    return true;
}

// FUNCTION: 0x004ED6F0
bool G2DA::GetIntByIndices(int rowIndex, int columnIndex, int *out)
{
    Gff4::StructReader root;
    Gff4::TemplateView layout;
    imageData->GetRootStructReader(&root);
    Gff4::Field *rows = root.GetTemplateView(&layout)->FindFieldById(Gff4::FieldId::G2DARowList);
    Gff4::ListReader list;
    ReadTableList(list, root, rows);
    Gff4::StructReader row = list.GetStructElement(rowIndex);
    unsigned int column = columnIndex + Gff4::FieldId::G2DAColumn1;
    unsigned int defaultValue = 0;
    Gff4::Field *cell = row.GetTemplateView(&layout)->FindFieldById(column);
    *out = row.ReadDword(cell, &defaultValue);
    return true;
}

// FUNCTION: 0x004ED7C0
bool G2DA::GetBoolByIndices(int rowIndex, int columnIndex, unsigned char *out)
{
    Gff4::ListReader list;
    Gff4::StructReader root;
    Gff4::TemplateView layout;
    imageData->GetRootStructReader(&root);
    Gff4::Field *rows = root.GetTemplateView(&layout)->FindFieldById(Gff4::FieldId::G2DARowList);
    ReadTableList(list, root, rows);
    Gff4::StructReader row = list.GetStructElement(rowIndex);
    unsigned int column = columnIndex + Gff4::FieldId::G2DAColumn1;
    {
        unsigned char defaultValue = 0;
        Gff4::Field *cell = row.GetTemplateView(&layout)->FindFieldById(column);
        *out = row.ReadByte(cell, &defaultValue) != 0;
    }
    return true;
}

// FUNCTION: 0x004ED8A0
bool G2DA::GetRowStruct(int rowIndex, Gff4::StructReader *out)
{
    Gff4::ListReader rows;
    Gff4::StructReader root;
    imageData->GetRootStructReader(&root);
    ReadTableList(rows, root, FindField(root, Gff4::FieldId::G2DARowList));
    int count = ListCount(rows);
    if (count > rowIndex)
    {
        *out = rows.GetStructElement(rowIndex);
        return true;
    }
    return false;
}

// FUNCTION: 0x004ED970
bool G2DA::GetCellTypeByIndices(int rowIndex, int columnIndex, int *out)
{
    Gff4::ListReader list;
    Gff4::StructReader root;
    imageData->GetRootStructReader(&root);
    const Gff4::FileHeader *hdr = imageData->data;
    // V0.2 records the column type explicitly. Earlier files use the cell's GFF type.
    if (hdr->fileVersion == 0x322e3056)
    {
        Gff4::Field *field = root.GetTemplateView().FindFieldById(Gff4::FieldId::G2DAColumnList);
        ReadTableList(list, root, field);
        Gff4::StructReader column = list.GetStructElement(columnIndex);
        {
            unsigned char defaultValue = 0;
            Gff4::Field *type = column.GetTemplateView().FindFieldById(Gff4::FieldId::G2DAColumnType);
            *out = column.ReadByte(type, &defaultValue);
        }
        return true;
    }
    else
    {
        Gff4::Field *rows = root.GetTemplateView().FindFieldById(Gff4::FieldId::G2DARowList);
        ReadTableList(list, root, rows);
        Gff4::StructReader row = list.GetStructElement(rowIndex);
        Gff4::Field *cell;
        if (!row.dataPtr)
            goto missingCell;
        cell = row.GetTemplateView().FindFieldById(columnIndex + Gff4::FieldId::G2DAColumn1);
        if (!cell)
        {
        missingCell:
            return false;
        }
        {
            bool result = true;
            switch (cell->typeWord)
            {
            case 0xe: // string
                *out = 0;
                break;
            case 5: // signed 32-bit integer
                *out = 1;
                break;
            case 8: // float
                *out = 2;
                break;
            case 0: // byte
                *out = 3;
                break;
            default:
                result = false;
                break;
            }
            return result;
        }
    }
}

// FUNCTION: 0x004EDBA0
bool G2DA::NumberRows(unsigned int first)
{
    Gff4::ListReader rows;
    Gff4::StructReader root;
    imageData->GetRootStructReader(&root);
    ReadTableList(rows, root, FindField(root, Gff4::FieldId::G2DARowList));
    unsigned int count = ListCount(rows);
    unsigned int next = first;
    for (unsigned int i = 0; i < count; ++i)
    {
        Gff4::StructReader row = rows.GetStructElement(i);
        Gff4::Field *field = FindField(row, Gff4::FieldId::G2DAColumn1);
        if (field)
        {
            char *address = row.dataPtr + field->offset;
            if (address)
            {
                memcpy(address, &next, sizeof(next));
                ++next;
            }
        }
    }
    return true;
}
