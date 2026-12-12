// The original translation unit of the object 0x004EBB60..0x004ECDD0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/CorePCH.h"
#include "M2DA.h"
#include "C2DASource.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECList.h"
#include "ECBase/ECString.h"
#include "G2DA.h"
#include "Gff4/Field.h"
#include "Gff4/FieldIds.h"
#include "Gff4/ImageView.h"
#include "Gff4/StructReader.h"
#include "Gff4/TemplateView.h"
#include <list>
#include <string.h>
#include <utility>
#include <vector>

// AddMatchingParts calls the list cursor's out-of-line default constructor.
template __declspec(noinline) std::pair<std::list<ECBase::ECString>::iterator, bool>::pair();

// An unbound row has no image or data. Its template index is set when a part supplies the row.
static inline Gff4::StructReader EmptyRow()
{
    Gff4::StructReader row;
    row.image = 0;
    row.imageSize = 0;
    row.dataPtr = 0;
    return row;
}

namespace ECBase
{
// Both the count constructor and Clear resize with the same unbound row.
template <> inline void ECDynArrayResizeDefault(std::vector<Gff4::StructReader> &v, unsigned int n)
{
    v.resize(n, EmptyRow());
}

inline void ECDynArrayResize(std::vector<Gff4::StructReader> &v, unsigned int n, const Gff4::StructReader *)
{
    ECDynArrayResizeDefault(v, n);
}

} // namespace ECBase

// FUNCTION: 0x004EBB60
void M2DA::ClearCounts()
{
    columnCount = 0;
    rowCount = 0;
    isLoaded = false;
}

// FUNCTION: 0x004EBB70
bool C2DASource::GetStringByRowIndex(unsigned int rowIndex, unsigned int columnHash, ECBase::ECString *out)
{
    int columnIndex = FindColumn(columnHash);
    if (columnIndex != -1)
    {
        return GetStringByIndices(rowIndex, columnIndex, out);
    }
    return false;
}

// FUNCTION: 0x004EBBB0
bool C2DASource::GetFloatByRowIndex(unsigned int rowIndex, unsigned int columnHash, float *out)
{
    int columnIndex = FindColumn(columnHash);
    if (columnIndex != -1)
    {
        return GetFloatByIndices(rowIndex, columnIndex, out);
    }
    return false;
}

// FUNCTION: 0x004EBBF0
bool C2DASource::FindRowAndColumn(unsigned int rowId, unsigned int columnHash, int *rowIndex, unsigned int *columnIndex)
{
    if (rowIndex != 0 && columnIndex != 0)
    {
        *rowIndex = FindRow(rowId);
        *columnIndex = FindColumn(columnHash);
        return *rowIndex != -1 && *columnIndex != -1;
    }
    return false;
}

// FUNCTION: 0x004EBC50
bool M2DA::GetCellTypeByRowId(int rowId, unsigned int columnHash, int *out)
{
    if (FindRowAndColumn(rowId, columnHash, &rowId, &columnHash))
    {
        return GetCellTypeByIndices(rowId, columnHash, out);
    }
    return false;
}

namespace Gff4
{
// FUNCTION: 0x004EBCA0
ECBase::ECString __cdecl ReadStringAt(void *base, unsigned int offset)
{
    const wchar_t *text;
    if (offset != 0xffffffff)
    {
        text = StructReader::ListPointer::EntriesAt<wchar_t>(static_cast<const char *>(base), offset);
    }
    else
    {
        text = L"";
    }
    return ECBase::ECString(text);
}

// FUNCTION: 0x004EBCF0
unsigned int ReadDwordAt(void *base, unsigned int offset)
{
    unsigned int value;
    memcpy(&value, static_cast<const char *>(base) + offset, sizeof(value));
    return value;
}

// FUNCTION: 0x004EBD00
ECBase::ECString __cdecl ReadWString(void *base, int fieldOffset)
{
    const void *field = static_cast<const char *>(base) + fieldOffset;
    return ReadStringAt(base, *static_cast<const unsigned int *>(field));
}

// FUNCTION: 0x004EBD30
__declspec(noinline) float ReadFloat(void *base, int fieldOffset)
{
    const void *field = static_cast<const char *>(base) + fieldOffset;
    return *static_cast<const float *>(field);
}

// FUNCTION: 0x004EBD40
unsigned char ReadByte(void *base, int fieldOffset)
{
    return static_cast<const unsigned char *>(base)[fieldOffset];
}

} // namespace Gff4

// The out-of-line copy of C2DASource's inline destructor: the unwind funclets
// of the derived constructors jump to it (0x00A7C873, 0x00A7C8C3, 0x00A7C913,
// 0x00A7C953).
// FUNCTION: 0x004EBD50 C2DASource::~C2DASource

// FUNCTION: 0x004EBD80
bool M2DA::GetStringByRowId(int rowId, unsigned int columnHash, ECBase::ECString *outWString)
{
    if (FindRowAndColumn(rowId, columnHash, &rowId, &columnHash))
        return GetStringByIndices(rowId, columnHash, outWString);
    return false;
}

// FUNCTION: 0x004EBDD0
bool M2DA::GetFloatByRowId(int rowId, unsigned int columnHash, float *out)
{
    if (FindRowAndColumn(rowId, columnHash, &rowId, &columnHash))
    {
        return GetFloatByIndices(rowId, columnHash, out);
    }
    return false;
}

// FUNCTION: 0x004EBE20
bool M2DA::GetIntByRowId(int rowId, unsigned int columnHash, int *out)
{
    if (FindRowAndColumn(rowId, columnHash, &rowId, &columnHash))
    {
        return GetIntByIndices(rowId, columnHash, out);
    }
    return false;
}

// FUNCTION: 0x004EBE70
bool M2DA::GetBoolByRowId(int rowId, unsigned int columnHash, unsigned char *out)
{
    if (FindRowAndColumn(rowId, columnHash, &rowId, &columnHash))
    {
        return GetBoolByIndices(rowId, columnHash, out);
    }
    return false;
}

// FUNCTION: 0x004EBEC0 ECBase::ECDynArray<Gff4::StructReader>::At

// FUNCTION: 0x004EBF00
ECBase::ECString Gff4::StructReader::ReadWString(Field *field, const ECBase::ECString &defaultText)
{
    if (field)
    {
        ImageView view;
        char *base = GetQword_0x0(&view)->data->Data();
        int offset = dataPtr + field->offset - base;
        return Gff4::ReadWString(base, offset);
    }
    return defaultText;
}

// FUNCTION: 0x004EBF70
float Gff4::StructReader::ReadFloat(Field *field, float *defaultValue)
{
    if (field)
    {
        ImageView view;
        char *base = GetQword_0x0(&view)->data->Data();
        int offset = dataPtr + field->offset - base;
        return Gff4::ReadFloat(base, offset);
    }
    return *defaultValue;
}

// FUNCTION: 0x004EBFC0
unsigned char Gff4::StructReader::ReadByte(Field *field, unsigned char *defaultValue)
{
    if (field)
    {
        ImageView view;
        char *base = GetQword_0x0(&view)->data->Data();
        int offset = dataPtr + field->offset - base;
        return Gff4::ReadByte(base, offset);
    }
    return *defaultValue;
}

// FUNCTION: 0x004EC010
ECBase::ECString Gff4::StructReader::ReadWStringById(unsigned int fieldId, const ECBase::ECString &fallback)
{
    return ReadWString(FindField(*this, fieldId), fallback);
}

// FUNCTION: 0x004EC060
float Gff4::StructReader::ReadFloatById(unsigned int fieldId, float *defaultValue)
{
    return ReadFloat(FindField(*this, fieldId), defaultValue);
}

// FUNCTION: 0x004EC0A0
unsigned char Gff4::StructReader::ReadByteById(unsigned int fieldId, unsigned char *defaultValue)
{
    return ReadByte(FindField(*this, fieldId), defaultValue);
}

// FUNCTION: 0x004EC0E0
int M2DA::FindColumn(unsigned int columnHash)
{
    if (!ownedParts.empty())
    {
        return ownedParts[0]->FindColumn(columnHash);
    }
    return -1;
}

// FUNCTION: 0x004EC130
int M2DA::FindRow(int rowId)
{
    Gff4::TemplateView layout;
    unsigned int defaultValue;
    ECBase::ECDynArray<Gff4::StructReader> &rows = rowReaders;
    int count = rows.size();
    if (count == 0)
    {
        return -1;
    }
    int lo = -1;
    int hi = count - 1;
    if (hi - lo > 1)
    {
        defaultValue = 0;
        do
        {
            int mid = (hi + lo) / 2;
            Gff4::StructReader &row = rows[mid];
            Gff4::Field *idField = row.GetTemplateView(&layout)->FindFieldById(Gff4::FieldId::G2DAColumn1);
            int id = row.ReadDword(idField, &defaultValue);
            if (rowId <= id)
            {
                hi = mid;
            }
            else
            {
                lo = mid;
            }
        } while (hi - lo > 1);
    }
    defaultValue = 0;
    Gff4::StructReader &row = rows[hi];
    Gff4::Field *idField = row.GetTemplateView(&layout)->FindFieldById(Gff4::FieldId::G2DAColumn1);
    if (static_cast<int>(row.ReadDword(idField, &defaultValue)) == rowId)
    {
        return hi;
    }
    return -1;
}

// FUNCTION: 0x004EC250
bool M2DA::GetStringByIndices(int rowIndex, int columnIndex, ECBase::ECString *outWString)
{
    if (HasCell(rowIndex, columnIndex))
    {
        *outWString =
            rowReaders.At(rowIndex)->ReadWStringById(columnIndex + Gff4::FieldId::G2DAColumn1, ECBase::ECString());
        return true;
    }
    return false;
}

// FUNCTION: 0x004EC370
bool M2DA::GetFloatByIndices(int rowIndex, int columnIndex, float *out)
{
    if (HasCell(rowIndex, columnIndex))
    {
        float defaultValue = 0.0f;
        *out = rowReaders.At(rowIndex)->ReadFloatById(columnIndex + Gff4::FieldId::G2DAColumn1, &defaultValue);
        return true;
    }
    return false;
}

// FUNCTION: 0x004EC420
bool M2DA::GetIntByIndices(int rowIndex, int columnIndex, int *out)
{
    if (HasCell(rowIndex, columnIndex))
    {
        unsigned int defaultValue = 0;
        *out = rowReaders.At(rowIndex)->ReadDwordById(columnIndex + Gff4::FieldId::G2DAColumn1, &defaultValue);
        return true;
    }
    return false;
}

// FUNCTION: 0x004EC4D0
bool M2DA::GetBoolByIndices(int rowIndex, int columnIndex, unsigned char *out)
{
    if (HasCell(rowIndex, columnIndex))
    {
        unsigned char defaultValue = 0;
        *out = rowReaders.At(rowIndex)->ReadByteById(columnIndex + Gff4::FieldId::G2DAColumn1, &defaultValue) != 0;
        return true;
    }
    return false;
}

// FUNCTION: 0x004EC580
bool M2DA::GetCellTypeByIndices(int rowIndex, int columnIndex, int *out)
{
    for (unsigned int i = 0; i < ownedParts.size() && ownedParts[i]; ++i)
    {
        int result = -1;
        if (ownedParts[i]->GetCellTypeByIndices(rowIndex, columnIndex, &result))
        {
            *out = result;
            return true;
        }
    }
    *out = -1;
    return false;
}

// FUNCTION: 0x004EC630 ECBase::ECDynArray<Gff4::StructReader>::ECDynArray(unsigned int)
// FUNCTION: 0x004EC6B0 ECBase::ECDynArray<Gff4::StructReader>::Clear

// FUNCTION: 0x004EC7A0
M2DA::M2DA(const wchar_t *name) : rowReaders(0), ownedParts(0)
{
    ClearCounts();
    resourcePrefix.Assign(name);
}

// FUNCTION: 0x004EC830
M2DA::M2DA(const ECBase::ECString &nameWString) : rowReaders(0), ownedParts(0)
{
    ClearCounts();
    resourcePrefix = nameWString;
}

// FUNCTION: 0x004EC8C0
void M2DA::Clear()
{
    columnCount = 0;
    rowCount = 0;
    isLoaded = false;
    resourcePrefix.Assign(L"");
    rowReaders.Clear(true);
    ownedParts.DeleteAllVirtual(1);
}

// Folded with ObjectNodeMesh::slot08 at 0x0055B450 (a byte member returned as it is).
bool M2DA::IsLoaded()
{
    return isLoaded;
}

// FUNCTION: 0x004EC900
bool M2DA::Reset()
{
    Clear();
    return true;
}

// FUNCTION: 0x004EC910
int M2DA::InsertRowForId(int rowId)
{
    int count = rowReaders.size();
    if (count == 0)
    {
        rowReaders.push_back(EmptyRow());
        return 0;
    }
    int lo = -1;
    int hi = count;
    if (hi - lo > 1)
    {
        unsigned int value = 0;
        do
        {
            int mid = (lo + hi) / 2;
            Gff4::StructReader &row = rowReaders[mid];
            Gff4::Field *idField = row.GetTemplateView().FindFieldById(Gff4::FieldId::G2DAColumn1);
            int id = row.ReadDword(idField, &value);
            if (rowId < id)
            {
                hi = mid;
            }
            else if (rowId <= id)
            {
                return -1;
            }
            else
            {
                lo = mid;
            }
        } while (hi - lo > 1);
    }
    rowReaders.InsertAt(EmptyRow(), hi);
    return hi;
}

// FUNCTION: 0x004ECA10
bool M2DA::MergePart(G2DA *g2da)
{
    if (g2da == 0)
    {
        return false;
    }
    int idColumn = g2da->FindColumn(0x66fbc936);
    if (idColumn == 0)
    {
        for (int row = 0; row < g2da->GetRowCount(); ++row)
        {
            int rowId;
            if (g2da->GetIntByIndices(row, idColumn, &rowId) == true)
            {
                int mergedRow = InsertRowForId(rowId);
                if (mergedRow != -1)
                {
                    g2da->GetRowStruct(row, &rowReaders[mergedRow]);
                }
            }
        }

        rowCount = rowReaders.size();
        if (columnCount == 0)
        {
            columnCount = g2da->GetColumnCount();
        }
        if (columnCount > 0 && rowCount > 0)
        {
            isLoaded = true;
        }
        return true;
    }
    return false;
}

// FUNCTION: 0x004ECAF0
M2DA::~M2DA()
{
    Clear();
}

// FUNCTION: 0x004ECB60
bool M2DA::AddPart(G2DA *g2da, bool reserveRows)
{
    if (!g2da || !g2da->Load())
        return false;
    if (reserveRows)
        g2da->NumberRows(GetRowCount() + 1);
    MergePart(g2da);
    return true;
}

// FUNCTION: 0x004ECBB0
bool M2DA::AddPartFromResource(ECBase::ECString *resource, bool reserveRows)
{
    unsigned int length = resource->size();
    if (length != 0)
    {
        return AddOwnedPart(new G2DA(*resource), reserveRows);
    }
    return false;
}

// ECList's cursor read inline: the element at a valid position (checked against
// the head), else the fallback at +0xC.
static inline ECBase::ECString &CursorElement(ECBase::ECList<ECBase::ECString> *list,
                                              const ECBase::ECList<ECBase::ECString>::Cursor &pos)
{
    if (pos.second)
        return *pos.first;
    return list->defaultValue;
}

// FUNCTION: 0x004ECC90
int M2DA::AddMatchingParts(ECBase::ECList<ECBase::ECString> *resourceList, bool reserveRows)
{
    int count = 0;
    unsigned prefixLength;
    if (resourceList != 0 && (prefixLength = resourcePrefix.size()) != 0)
    {
        ECBase::ECList<ECBase::ECString>::Cursor pos;
        resourceList->GetFirst(&pos);
        while (pos.second)
        {
            ECBase::ECString *resource = &CursorElement(resourceList, pos);
            if (resource->PrefixEqualsNoCase(&resourcePrefix, prefixLength) == true &&
                AddPartFromResource(resource, reserveRows))
            {
                ++count;
            }
            resourceList->GetNext_0xC(&pos);
        }
        return count;
    }
    return -1;
}

// Folded with Physics::PhysicsActor::GetUnk40 (0x00875210).
unsigned int M2DA::GetColumnCount()
{
    return static_cast<unsigned int>(columnCount);
}

// Folded with Fesl::GameManagerParametersImpl::GetDemanglerType (0x00424040).
int M2DA::vf14()
{
    return rowCount;
}

// the exe folds this trivial body with Stub::ReturnFalse (0x005C5E80)
bool M2DA::Load()
{
    return false;
}

// Folded by /OPT:ICF with C2DASource::Get*ByRowIndex.
bool M2DA::GetStringByRowIndex(unsigned int rowIndex, unsigned int columnHash, ECBase::ECString *out)
{
    int columnIndex = FindColumn(columnHash);
    if (columnIndex != -1)
    {
        return GetStringByIndices(rowIndex, columnIndex, out);
    }
    return false;
}

bool M2DA::GetFloatByRowIndex(unsigned int rowIndex, unsigned int columnHash, float *out)
{
    int columnIndex = FindColumn(columnHash);
    if (columnIndex != -1)
    {
        return GetFloatByIndices(rowIndex, columnIndex, out);
    }
    return false;
}

bool M2DA::GetIntByRowIndex(int rowIndex, unsigned int columnHash, int *out)
{
    int columnIndex = FindColumn(columnHash);
    if (columnIndex != -1)
        return GetIntByIndices(rowIndex, columnIndex, out);
    return false;
}

bool M2DA::GetBoolByRowIndex(int rowIndex, unsigned int columnHash, unsigned char *out)
{
    int columnIndex = FindColumn(columnHash);
    if (columnIndex != -1)
    {
        return GetBoolByIndices(rowIndex, columnIndex, out);
    }
    return false;
}
