// The original translation unit of the object 0x004EBB60..0x004ECDD0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/ResourcesPCH.h"
#include "C2DASource.h"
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

template void ECBase::ECDynArray<Gff4::StructReader>::Clear(bool);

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

#include <string.h>
#include "Math/PointUA4f.h"
#include "SmartData/Attribute.h"
#include "GroupHostility.h"
#include "Journal.h"
#include "ArmyControl.h"
#include "CAmbientDialogManager.h"
#include "ScriptVariableTable.h"
#include "CGameObject.h"
#include "MapObject.h"
#include "SaveSchema.h"
#include "Endian.h"
#include "ECBase/ECDynArray.h"
#include "Gff4/Field.h"
#include "Gff4/Template.h"
#include "Gff4/TypeWord.h"
#include "Gff4/Block.h"
#include "Gff4/TemplateView.h"
#include "Gff4/File.h"
#include "Gff4/RootedFile.h"
#include "StringTable.h"
#include "ECBase/ECString.h"
#include "Gff4/FieldIds.h"
#include "LocString.h"
#include "Gff4/ImageView.h"
#include "Gff4/ListReader.h"
#include "Gff4/ValueRef.h"
#include <string>
#include <intrin.h>
#include <xmmintrin.h>

typedef std::wstring WideString;

#include "G2DA.h"

static __forceinline void SetList(Gff4::ListReader &list, unsigned int firstOffset, unsigned int secondOffset,
                                  const Gff4::ImageHeader *image, unsigned int size, unsigned int type)
{
    list.base = const_cast<char *>(reinterpret_cast<const char *>(image) + firstOffset + secondOffset);
    list.imageAddress = reinterpret_cast<unsigned int>(image);
    list.imageSize = size;
    list.elementType = type;
}

static __forceinline unsigned int ListCount(const Gff4::ListReader &list)
{
    return list.first ? *list.first : 0;
}

extern const unsigned int DAT_00AF046C;

// From src/Resources/0x004EBB60_M2DA_ClearCounts.cpp
// FUNCTION: 0x004EBB60
void M2DA::ClearCounts()
{
    columnCount = 0;
    rowCount = 0;
    isLoaded = 0;
}

// From src/Resources/0x004EBB70_C2DASource_GetStringByRowIndex.cpp
// FUNCTION: 0x004EBB70
bool C2DASource::GetStringByRowIndex(unsigned int rowIndex, unsigned int columnHash, void *out)
{
    int columnIndex = FindColumn(columnHash);
    if (columnIndex != -1)
    {
        return GetStringByIndices(rowIndex, columnIndex, out);
    }
    return false;
}

// From src/Resources/0x004EBBB0_C2DASource_GetFloatByRowIndex.cpp
// FUNCTION: 0x004EBBB0
bool C2DASource::GetFloatByRowIndex(unsigned int rowIndex, unsigned int columnHash, void *out)
{
    int columnIndex = FindColumn(columnHash);
    if (columnIndex != -1)
    {
        return GetFloatByIndices(rowIndex, columnIndex, (float *)out);
    }
    return false;
}

// From src/Resources/0x004EBBF0_C2DASource_FindRowAndColumn.cpp
// FUNCTION: 0x004EBBF0
bool C2DASource::FindRowAndColumn(unsigned int rowId, unsigned int columnHash, int *rowIndex, int *columnIndex)
{
    if (rowIndex != 0 && columnIndex != 0)
    {
        *rowIndex = FindRow(rowId);
        *columnIndex = FindColumn(columnHash);
        return *rowIndex != -1 && *columnIndex != -1;
    }
    return false;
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

namespace Gff4
{
// FUNCTION: 0x004EBCA0
ECBase::ECString __cdecl ReadStringAt(void *base, unsigned int offset)
{
    const wchar_t *s;
    if (offset != 0xffffffff)
    {
        s = reinterpret_cast<const wchar_t *>(static_cast<const char *>(base) + offset + 4);
    }
    else
    {
        s = L"";
    }
    return ECBase::ECString(s);
}

} // namespace Gff4

// From src/Resources/0x004EBCF0_Gff4_ReadDwordAt.cpp
// Candidate for 0x004EBCF0 Gff4::ReadDwordAt. Check: python tools/daocheck.py
// <this file> Put the declarations it needs above (classes, callees, globals),
// then the function.

namespace Gff4
{
unsigned int ReadDwordAt(void *base, unsigned int offset);

}

// FUNCTION: 0x004EBCF0
unsigned int Gff4::ReadDwordAt(void *base, unsigned int offset)
{
    unsigned int v;
    memcpy(&v, static_cast<const char *>(base) + offset, sizeof(v));
    return v;
}

// From src/Resources/0x004EBD00_Gff4_ReadWString.cpp
// FUNCTION: 0x004EBD00
namespace Gff4
{
ECBase::ECString __cdecl ReadWString(void *base, int fieldOffset)
{
    return ReadStringAt(base, *reinterpret_cast<unsigned int *>(static_cast<char *>(base) + fieldOffset));
}
} // namespace Gff4

namespace Gff4
{
// FUNCTION: 0x004EBD30
__declspec(noinline) float ReadFloat(void *base, int fieldOffset)
{
    return *(float *)(reinterpret_cast<char *>(base) + fieldOffset);
}

unsigned char ReadByte(void *base, int fieldOffset);

} // namespace Gff4

// FUNCTION: 0x004EBD40
unsigned char Gff4::ReadByte(void *base, int fieldOffset)
{
    return static_cast<const unsigned char *>(base)[fieldOffset];
}

// The out-of-line copy of C2DASource's inline destructor: the unwind funclets
// of the derived constructors jump to it (0x00A7C873, 0x00A7C8C3, 0x00A7C913,
// 0x00A7C953).
// FUNCTION: 0x004EBD50 C2DASource::~C2DASource

// Folded by /OPT:ICF with C2DASource::Get*ByRowIndex.
bool G2DA::GetStringByRowIndex(unsigned int rowIndex, unsigned int columnHash, void *out)
{
    int columnIndex = FindColumn(columnHash);
    if (columnIndex != -1)
    {
        return GetStringByIndices(rowIndex, columnIndex, out);
    }
    return false;
}

bool G2DA::GetFloatByRowIndex(unsigned int rowIndex, unsigned int columnHash, void *out)
{
    int columnIndex = FindColumn(columnHash);
    if (columnIndex != -1)
    {
        return GetFloatByIndices(rowIndex, columnIndex, (float *)out);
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

// From src/Resources/0x004EBF00_Gff4_StructReader_ReadWString.cpp
// FUNCTION: 0x004EBF00
ECBase::ECString Gff4::StructReader::ReadWString(void *field, const ECBase::ECString &defaultText)
{
    if (field != 0)
    {
        unsigned int local[2];
        int *p = (int *)GetQword_0x0(&local[0]);
        int *q = (int *)*p;
        char *base = (char *)q + ((ImageHeader *)q)->dataBase;
        int off = ((Field *)field)->offset + (int)dataPtr - (int)base;
        return Gff4::ReadWString(base, off);
    }
    return defaultText;
}

// From src/Resources/0x004EBF70_Gff4_StructReader_ReadFloat.cpp
// FUNCTION: 0x004EBF70
float Gff4::StructReader::ReadFloat(void *field, float *defaultValue)
{
    if (field != 0)
    {
        unsigned int local[2];
        int obj = *(int *)GetQword_0x0(local);
        int base = ((ImageHeader *)obj)->dataBase + obj;
        int off = (int)dataPtr + ((Field *)field)->offset - base;
        return Gff4::ReadFloat((void *)base, off);
    }
    return *defaultValue;
}

// From src/Resources/0x004EBFC0_Gff4_StructReader_ReadByte.cpp
// FUNCTION: 0x004EBFC0
unsigned char Gff4::StructReader::ReadByte(void *field, unsigned char *defaultValue)
{
    if (field != 0)
    {
        unsigned int buf[2];
        StructReader *s = this;
        unsigned int *q = s->GetQword_0x0(buf);
        int b = *(int *)(*(int *)q + 0x18) + *(int *)q;
        return Gff4::ReadByte((void *)b, ((int *)field)[2] + (int)dataPtr - b);
    }
    return *defaultValue;
}

// From src/Resources/0x004EC010_Gff4_StructReader_ReadWStringById.cpp
// FUNCTION: 0x004EC010
ECBase::ECString Gff4::StructReader::ReadWStringById(unsigned int fieldId, const ECBase::ECString &fallback)
{
    struct B
    {
        int a, b, c, d;
    } buf;
    Field *f = GetTemplateView(&buf)->FindFieldById(fieldId);
    return ReadWString(f, fallback);
}

// From src/Resources/0x004EC060_Gff4_StructReader_ReadFloatById.cpp
// FUNCTION: 0x004EC060
float Gff4::StructReader::ReadFloatById(unsigned int fieldId, float *defaultValue)
{
    struct B
    {
        int a, b, c, d;
    } buf;
    Field *f = GetTemplateView(&buf)->FindFieldById(fieldId);
    return ReadFloat(f, defaultValue);
}

// From src/Resources/0x004EC0A0_Gff4_StructReader_ReadByteById.cpp
// FUNCTION: 0x004EC0A0
unsigned char Gff4::StructReader::ReadByteById(unsigned int fieldId, unsigned char *defaultValue)
{
    struct B
    {
        int a, b, c, d;
    } buf;
    Field *f = GetTemplateView(&buf)->FindFieldById(fieldId);
    return ReadByte(f, defaultValue);
}

void dao_emit_StructReader_comdats(Gff4::StructReader *r, void *out, unsigned int id, const void *vref,
                                   const float *def);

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
            *(ECBase::ECString *)outWString = (*(Gff4::StructReader *)rowReaders.At(rowIndex))
                                                  .ReadWStringById(columnIndex + 0x2715, ECBase::ECString());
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

// From src/Resources/0x004ECD50_C2DASource_GetIntByRowIndex.cpp
// FUNCTION: 0x004ECD50
bool C2DASource::GetIntByRowIndex(int rowIndex, unsigned int columnHash, int *out)
{
    int columnIndex = FindColumn(columnHash);
    if (columnIndex != -1)
        return GetIntByIndices(rowIndex, columnIndex, out);
    return false;
}

// From src/Resources/0x004ECD90_C2DASource_GetBoolByRowIndex.cpp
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
