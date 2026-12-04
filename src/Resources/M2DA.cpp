#include "M2DA.h"

template __declspec(noinline) std::pair<std::list<ECBase::ECString>::iterator, bool>::pair();
#include "Gff4/StructReader.h"

namespace ECBase
{
template <> __forceinline void ECDynArrayResizeDefault(std::vector<Gff4::StructReader> &v, unsigned int n)
{
    v.resize(n, Gff4::StructReader(0, 0, 0));
}
template <class T> __forceinline void ECDynArrayResize(std::vector<T> &v, unsigned int n, const Gff4::StructReader *)
{
    v.resize(n, Gff4::StructReader(0, 0, 0));
}
} // namespace ECBase

// VC8 passes the result string in the first, hidden stack argument.
typedef ECBase::ECString (Gff4::StructReader::*ReadStringValue)(unsigned int, const ECBase::ECString &);

template void ECBase::ECDynArray<Gff4::StructReader>::Clear(bool);

// From src/Resources/0x004EBB60_M2DA_ClearCounts.cpp
// FUNCTION: 0x004EBB60
void M2DA::ClearCounts()
{
    columnCount = 0;
    rowCount = 0;
    isLoaded = 0;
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

// From src/Resources/0x004EBC50_M2DA_GetCellTypeByRowId.cpp
// FUNCTION: 0x004EBC50
bool M2DA::GetCellTypeByRowId(int rowId, unsigned int columnHash, int *out)
{
    if (FindRowAndColumn(rowId, columnHash, (int *)&rowId, (int *)&columnHash))
    {
        return GetCellTypeByIndices((int)rowId, (int)columnHash, (int *)out);
    }
    return false;
}

// From src/Resources/0x004EBD80_M2DA_GetStringByRowId.cpp
// FUNCTION: 0x004EBD80
bool M2DA::GetStringByRowId(int rowId, unsigned int columnHash, void *outWString)
{
    if (FindRowAndColumn(rowId, columnHash, &rowId, (int *)&columnHash))
        return GetStringByIndices(rowId, columnHash, outWString);
    return false;
}

// From src/Resources/0x004EBDD0_M2DA_GetFloatByRowId.cpp
// FUNCTION: 0x004EBDD0
bool M2DA::GetFloatByRowId(int rowId, unsigned int columnHash, float *out)
{
    if (FindRowAndColumn(rowId, columnHash, &rowId, (int *)&columnHash))
    {
        return GetFloatByIndices(rowId, columnHash, out);
    }
    return false;
}

// From src/Resources/0x004EBE20_M2DA_GetIntByRowId.cpp
// FUNCTION: 0x004EBE20
bool M2DA::GetIntByRowId(int rowId, unsigned int columnHash, int *out)
{
    if (FindRowAndColumn(rowId, columnHash, &rowId, (int *)&columnHash))
    {
        return GetIntByIndices(rowId, columnHash, out);
    }
    return false;
}

// From src/Resources/0x004EBE70_M2DA_GetBoolByRowId.cpp
// FUNCTION: 0x004EBE70
bool M2DA::GetBoolByRowId(int rowId, unsigned int columnHash, unsigned char *out)
{
    if (FindRowAndColumn(rowId, columnHash, &rowId, (int *)&columnHash))
    {
        return GetBoolByIndices(rowId, columnHash, out);
    }
    return false;
}

// From src/Resources/0x004EC0E0_M2DA_FindColumn.cpp
// FUNCTION: 0x004EC0E0
int M2DA::FindColumn(unsigned int columnHash)
{
    if (!ownedParts.empty())
    {
        return ownedParts[0]->FindColumn(columnHash);
    }
    return -1;
}

// From src/Resources/0x004EC130_M2DA_FindRow.cpp
// FUNCTION: 0x004EC130
int M2DA::FindRow(int rowId)
{
    Gff4::TemplateView buf;
    unsigned int local14;
    ECBase::ECDynArray<Gff4::StructReader> &rows = rowReaders;
    int count = rows.size();
    if (count == 0)
    {
        return -1;
    }
    int lo = -1;
    int hi = count - 1;
    if (1 < hi - lo)
    {
        local14 = 0;
        do
        {
            int mid = (hi + lo) / 2;
            Gff4::StructReader &el = rows[mid];
            void *f = el.GetTemplateView(&buf)->FindFieldById(0x2715);
            int v = el.ReadDword(f, &local14);
            if (rowId <= v)
            {
                hi = mid;
            }
            else
            {
                lo = mid;
            }
        } while (1 < hi - lo);
    }
    local14 = 0;
    Gff4::StructReader &el = rows[hi];
    void *f = el.GetTemplateView(&buf)->FindFieldById(0x2715);
    if ((int)el.ReadDword(f, &local14) == rowId)
    {
        return hi;
    }
    return -1;
}

// From src/Resources/0x004EC250_M2DA_GetStringByIndices.cpp
// FUNCTION: 0x004EC250
bool M2DA::GetStringByIndices(int rowIndex, int columnIndex, void *outWString)
{
    if (!rowReaders.empty() && rowIndex < (int)rowReaders.size())
    {
        if (columnIndex < rowReaders[rowIndex].GetTemplateView().GetFieldCount())
        {
            *(ECBase::ECString *)outWString = ((*(Gff4::StructReader *)rowReaders.At(rowIndex)).*
                                               reinterpret_cast<ReadStringValue>(&Gff4::StructReader::ReadWStringById))(
                columnIndex + 0x2715, ECBase::ECString());
            return true;
        }
    }
    return false;
}

// From src/Resources/0x004EC370_M2DA_GetFloatByIndices.cpp
// FUNCTION: 0x004EC370
bool M2DA::GetFloatByIndices(int rowIndex, int columnIndex, float *out)
{
    if (!rowReaders.empty() && rowIndex < (int)rowReaders.size())
    {
        if (columnIndex < rowReaders[rowIndex].GetTemplateView().GetFieldCount())
        {
            float def = 0.0f;
            *out = (*(Gff4::StructReader *)rowReaders.At(rowIndex)).ReadFloatById(columnIndex + 0x2715, &def);
            return true;
        }
    }
    return false;
}

// From src/Resources/0x004EC420_M2DA_GetIntByIndices.cpp
// FUNCTION: 0x004EC420
bool M2DA::GetIntByIndices(int rowIndex, int columnIndex, int *out)
{
    if (!rowReaders.empty() && rowIndex < (int)rowReaders.size())
    {
        if (columnIndex < rowReaders[rowIndex].GetTemplateView().GetFieldCount())
        {
            unsigned int def = 0;
            *out = (*(Gff4::StructReader *)rowReaders.At(rowIndex)).ReadDwordById(columnIndex + 0x2715, &def);
            return true;
        }
    }
    return false;
}

// From src/Resources/0x004EC4D0_M2DA_GetBoolByIndices.cpp
// FUNCTION: 0x004EC4D0
bool M2DA::GetBoolByIndices(int rowIndex, int columnIndex, unsigned char *out)
{
    if (!rowReaders.empty() && rowIndex < (int)rowReaders.size())
    {
        if (columnIndex < rowReaders[rowIndex].GetTemplateView().GetFieldCount())
        {
            unsigned char def = 0;
            *out = (*(Gff4::StructReader *)rowReaders.At(rowIndex)).ReadByteById(columnIndex + 0x2715, &def) != 0;
            return true;
        }
    }
    return false;
}

// From src/Resources/0x004EC580_M2DA_GetCellTypeByIndices.cpp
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

// From src/Resources/0x004EC7A0_M2DA_M2DA.cpp
// FUNCTION: 0x004EC7A0
M2DA::M2DA(const wchar_t *name) : rowReaders(0), ownedParts(0)
{
    ClearCounts();
    resourcePrefix.Assign(name);
}

// From src/Resources/0x004EC830_M2DA_M2DA.cpp
// FUNCTION: 0x004EC830
M2DA::M2DA(const ECBase::ECString &nameWString) : rowReaders(0), ownedParts(0)
{
    ClearCounts();
    resourcePrefix = nameWString;
}

// From src/Resources/0x004EC8C0_M2DA_Clear.cpp
// FUNCTION: 0x004EC8C0
void M2DA::Clear()
{
    columnCount = 0;
    rowCount = 0;
    isLoaded = 0;
    resourcePrefix.Assign((const wchar_t *)"");
    rowReaders.Clear(true);
    ownedParts.DeleteAllVirtual(1);
}

// From src/Resources/0x004EC900_M2DA_Reset.cpp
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

static __forceinline Gff4::StructReader EmptyRow()
{
    Gff4::StructReader row;
    row.image = 0;
    row.imageSize = 0;
    row.dataPtr = 0;
    return row;
}

// From src/Resources/0x004EC910_M2DA_InsertRowForId.cpp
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
            Gff4::StructReader &sr = rowReaders[mid];
            void *field = sr.GetTemplateView().FindFieldById(0x2715);
            int val = sr.ReadDword(field, &value);
            if (rowId < val)
            {
                hi = mid;
            }
            else if (rowId <= val)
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

// From src/Resources/0x004ECA10_M2DA_MergePart.cpp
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
            isLoaded = 1;
        }
        return true;
    }
    return false;
}

// From src/Resources/0x004ECAF0_M2DA_M2DA.cpp
// FUNCTION: 0x004ECAF0
M2DA::~M2DA()
{
    Clear();
}

// From src/Resources/0x004ECB60_M2DA_AddPart.cpp
// FUNCTION: 0x004ECB60
bool M2DA::AddPart(void *g2da, bool reserveRows)
{
    if (g2da != 0)
    {
        if (((C2DASource *)g2da)->Load())
        {
            if (reserveRows)
            {
                ((G2DA *)g2da)->NumberRows((unsigned int)(GetRowCount() + 1));
            }
            MergePart((G2DA *)g2da);
            return true;
        }
    }
    return false;
}

// From src/Resources/0x004ECBB0_M2DA_AddPartFromResource.cpp
// FUNCTION: 0x004ECBB0
bool M2DA::AddPartFromResource(void *resource, bool reserveRows)
{
    ECBase::ECString *name = (ECBase::ECString *)resource;
    unsigned int length = name->size();
    if (length != 0)
    {
        return AddOwnedPart(new G2DA(*name), reserveRows);
    }
    return false;
}

struct CursorPeek : std::list<ECBase::ECString>::iterator
{
    void *Node() const volatile
    {
        return _Ptr;
    }
};
struct ListPeek : std::list<ECBase::ECString>
{
    static ECBase::ECString &ValueOf(void *node)
    {
        return ((_Nodeptr)node)->_Myval;
    }
    static void *Head(const std::list<ECBase::ECString> *list)
    {
        return ((const ListPeek *)list)->_Myhead;
    }
};
// ECList's cursor read inline: the element at a valid position (checked against
// the head), else the fallback at +0xC.
static __forceinline ECBase::ECString &CursorElement(ECBase::ECList<ECBase::ECString> *list,
                                                     const ECBase::ECList<ECBase::ECString>::Cursor &pos)
{
    if (pos.second)
    {
        const volatile CursorPeek &iter = *(const volatile CursorPeek *)&pos.first;
        const std::list<ECBase::ECString> *container = (const std::list<ECBase::ECString> *)iter._Mycont;
        if (!container)
            _invalid_parameter_noinfo();
        void *node = iter.Node();
        if (node == ListPeek::Head(container))
            _invalid_parameter_noinfo();
        return ListPeek::ValueOf(node);
    }
    return list->defaultValue;
}

// From src/Resources/0x004ECC90_M2DA_AddMatchingParts.cpp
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
            if (resource->PrefixEqualsNoCase(&resourcePrefix, static_cast<const volatile unsigned &>(prefixLength)) ==
                    true &&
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

// the exe folds this trivial body with Stub::ReturnFalse (0x005C5E80)
bool M2DA::Load()
{
    return 0;
}

// Folded by /OPT:ICF with C2DASource::Get*ByRowIndex.
bool M2DA::GetStringByRowIndex(unsigned int rowIndex, unsigned int columnHash, void *out)
{
    int columnIndex = FindColumn(columnHash);
    if (columnIndex != -1)
    {
        return GetStringByIndices(rowIndex, columnIndex, out);
    }
    return false;
}

bool M2DA::GetFloatByRowIndex(unsigned int rowIndex, unsigned int columnHash, void *out)
{
    int columnIndex = FindColumn(columnHash);
    if (columnIndex != -1)
    {
        return GetFloatByIndices(rowIndex, columnIndex, (float *)out);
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

// Folded with ECBase::ECDynArray<Multithreading::Thread *>::DeleteAllVirtual (0x007B7440).
template <> void ECBase::ECDynArray<G2DA *>::DeleteAllVirtual(unsigned char release)
{
    const size_t count = size();
    for (size_t i = 0; i < count; ++i)
    {
        G2DA *part = ElementAt(i);
        if (part != 0)
        {
            delete part;
        }
    }
    if (release)
    {
        clear();
        std::vector<G2DA *>().swap(*this);
    }
    else
    {
        resize(0, 0);
    }
}

// Folded with ECBase::ECDynArray<GameModeRequest>::InsertAt (0x00641220).
template <> void ECBase::ECDynArray<Gff4::StructReader>::InsertAt(const Gff4::StructReader &value, unsigned int index)
{
    if (index < this->size())
    {
        this->insert(this->begin() + index, value);
    }
    else
    {
        this->push_back(value);
    }
}
