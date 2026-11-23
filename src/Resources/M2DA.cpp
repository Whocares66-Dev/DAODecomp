#include "../../include/M2DA.h"
#include "Gff4/StructReader.h"

// VC8 passes the result string in the first, hidden stack argument.
typedef std::wstring (Gff4::StructReader::*ReadStringValue)(unsigned int, const std::wstring&);

extern "C" void __cdecl _invalid_parameter_noinfo();

extern unsigned char DAT_00adef14;

namespace ECBase {
struct unk_ptr;
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    void DeleteAllVirtual(unsigned char freeStorage);
    int pad[4];
};
}

class GameModeController {
public:
    void InsertRequest(const Gff4::StructReader& val, int index);
};

void* __cdecl operator_new(unsigned int size);

void __cdecl _invalid_parameter_noinfo();

// From src/Resources/0x004EBB60_M2DA_ClearCounts.cpp
// FUNCTION: 0x004EBB60
void M2DA::ClearCounts()
{
    unk40 = 0;
    unk44 = 0;
    unk48 = 0;
}

// From src/Resources/0x004EBC50_M2DA_GetCellTypeByRowId.cpp
// FUNCTION: 0x004EBC50
bool M2DA::GetCellTypeByRowId(unsigned int rowId, unsigned int columnHash, void* out)
{
    if (FindRowAndColumn(rowId, columnHash, (int*)&rowId, (int*)&columnHash)) {
        return GetCellTypeByIndices((int)rowId, (int)columnHash, (int*)out);
    }
    return false;
}

// From src/Resources/0x004EBD80_M2DA_GetStringByRowId.cpp
// FUNCTION: 0x004EBD80
bool M2DA::GetStringByRowId(int rowId, unsigned int columnHash, void* outWString)
{
    if (FindRowAndColumn(rowId, columnHash, &rowId, (int*)&columnHash))
        return GetStringByIndices(rowId, columnHash, outWString);
    return false;
}

// From src/Resources/0x004EBDD0_M2DA_GetFloatByRowId.cpp
// FUNCTION: 0x004EBDD0
bool M2DA::GetFloatByRowId(int rowId, unsigned int columnHash, float* out)
{
    if (FindRowAndColumn(rowId, columnHash, &rowId, (int*)&columnHash)) {
        return GetFloatByIndices(rowId, columnHash, out);
    }
    return false;
}

// From src/Resources/0x004EBE20_M2DA_GetIntByRowId.cpp
// FUNCTION: 0x004EBE20
bool M2DA::GetIntByRowId(int rowId, unsigned int columnHash, int* out)
{
    if (FindRowAndColumn(rowId, columnHash, &rowId, (int*)&columnHash)) {
        return GetIntByIndices(rowId, columnHash, out);
    }
    return false;
}

// From src/Resources/0x004EBE70_M2DA_GetBoolByRowId.cpp
// FUNCTION: 0x004EBE70
bool M2DA::GetBoolByRowId(int rowId, unsigned int columnHash, unsigned char* out)
{
    if (FindRowAndColumn(rowId, columnHash, &rowId, (int*)&columnHash)) {
        return GetBoolByIndices(rowId, columnHash, out);
    }
    return false;
}

// From src/Resources/0x004EC0E0_M2DA_FindColumn.cpp
// FUNCTION: 0x004EC0E0
int M2DA::FindColumn(unsigned int columnHash)
{
    if (!unk30.empty()) {
        return unk30[0]->FindColumn(columnHash);
    }
    return -1;
}

// From src/Resources/0x004EC130_M2DA_FindRow.cpp
// FUNCTION: 0x004EC130
int M2DA::FindRow(int rowId)
{
    int buf[4];
    unsigned int local14;
    std::vector<Gff4::StructReader>& rows = unk20;
    int count = rows.size();
    if (count == 0) {
        return -1;
    }
    int lo = -1;
    int hi = count - 1;
    if (1 < hi - lo) {
        local14 = 0;
        do {
            int mid = (hi + lo) / 2;
            Gff4::StructReader& el = rows[mid];
            void* f = el.GetTemplateView(buf)->FindFieldById(0x2715);
            int v = el.ReadDword(f, &local14);
            if (rowId <= v) {
                hi = mid;
            } else {
                lo = mid;
            }
        } while (1 < hi - lo);
    }
    local14 = 0;
    Gff4::StructReader& el = rows[hi];
    void* f = el.GetTemplateView(buf)->FindFieldById(0x2715);
    if ((int)el.ReadDword(f, &local14) == rowId) {
        return hi;
    }
    return -1;
}

// From src/Resources/0x004EC250_M2DA_GetStringByIndices.cpp
// FUNCTION: 0x004EC250
bool M2DA::GetStringByIndices(int rowIndex, int columnIndex, void* outWString)
{
    if (!unk20.empty() && rowIndex < (int)unk20.size()) {
        if (columnIndex < unk20[rowIndex].GetTemplateView().GetFieldCount()) {
            *(std::wstring*)outWString = (unk20.at(rowIndex).*reinterpret_cast<ReadStringValue>(&Gff4::StructReader::ReadWStringById))(columnIndex + 0x2715, std::wstring());
            return true;
        }
    }
    return false;
}

// From src/Resources/0x004EC370_M2DA_GetFloatByIndices.cpp
// FUNCTION: 0x004EC370
bool M2DA::GetFloatByIndices(int rowIndex, int columnIndex, float* out)
{
 if (!unk20.empty() && rowIndex < (int)unk20.size()) {
  if (columnIndex < unk20[rowIndex].GetTemplateView().GetFieldCount()) {
   float def = 0.0f;
   *out = unk20.at(rowIndex).ReadFloatById(columnIndex + 0x2715, &def);
   return true;
  }
 }
 return false;
}

// From src/Resources/0x004EC420_M2DA_GetIntByIndices.cpp
// FUNCTION: 0x004EC420
bool M2DA::GetIntByIndices(int rowIndex, int columnIndex, int* out)
{
    if (!unk20.empty() && rowIndex < (int)unk20.size()) {
        if (columnIndex < unk20[rowIndex].GetTemplateView().GetFieldCount()) {
            unsigned int def = 0;
            *out = unk20.at(rowIndex).ReadDwordById(columnIndex + 0x2715, &def);
            return true;
        }
    }
    return false;
}

// From src/Resources/0x004EC4D0_M2DA_GetBoolByIndices.cpp
// FUNCTION: 0x004EC4D0
bool M2DA::GetBoolByIndices(int rowIndex, int columnIndex, unsigned char* out)
{
 if (!unk20.empty() && rowIndex < (int)unk20.size()) {
  if (columnIndex < unk20[rowIndex].GetTemplateView().GetFieldCount()) {
   unsigned char def = 0;
   *out = unk20.at(rowIndex).ReadByteById(columnIndex + 0x2715, &def) != 0;
   return true;
  }
 }
 return false;
}

// From src/Resources/0x004EC580_M2DA_GetCellTypeByIndices.cpp
// FUNCTION: 0x004EC580
bool M2DA::GetCellTypeByIndices(int rowIndex, int columnIndex, int* out)
{
    for (unsigned int i = 0; i < unk30.size() && unk30[i]; ++i) {
        int result = -1;
        if (unk30[i]->GetCellTypeByIndices(rowIndex, columnIndex, &result)) {
            *out = result;
            return true;
        }
    }
    *out = -1;
    return false;
}

// From src/Resources/0x004EC7A0_M2DA_M2DA.cpp
// FUNCTION: 0x004EC7A0
M2DA::M2DA(void* name) : unk20(0), unk30(0)
{
    ClearCounts();
    ((ECBase::ECString*)&unk4)->Assign(name);
}

// From src/Resources/0x004EC830_M2DA_M2DA.cpp
// FUNCTION: 0x004EC830
M2DA::M2DA(const std::wstring& nameWString) : unk20(0), unk30(0)
{
    ClearCounts();
    unk4 = nameWString;
}

// From src/Resources/0x004EC8C0_M2DA_Clear.cpp
// FUNCTION: 0x004EC8C0
void M2DA::Clear()
{
    unk40 = 0;
    unk44 = 0;
    unk48 = 0;
    ((ECBase::ECString*)&unk4)->Assign((const wchar_t*)&DAT_00adef14);
    unk20._Tidy(true);
    ((ECBase::ECDynArray<ECBase::unk_ptr>*)&unk30)->DeleteAllVirtual(1);
}

// From src/Resources/0x004EC900_M2DA_Reset.cpp
// FUNCTION: 0x004EC900
bool M2DA::Reset()
{
    Clear();
    return true;
}

static __forceinline Gff4::StructReader EmptyRow() {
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
    int count = unk20.size();
    if (count == 0) {
        unk20.push_back(EmptyRow());
        return 0;
    }
    int lo = -1;
    int hi = count;
    if (hi - lo > 1) {
        unsigned int value = 0;
        do {
            int mid = (lo + hi) / 2;
            Gff4::StructReader& sr = unk20[mid];
            void* field = sr.GetTemplateView().FindFieldById(0x2715);
            int val = sr.ReadDword(field, &value);
            if (rowId < val) {
                hi = mid;
            } else if (rowId <= val) {
                return -1;
            } else {
                lo = mid;
            }
        } while (hi - lo > 1);
    }
    ((GameModeController*)&unk20)->InsertRequest(EmptyRow(), hi);
    return hi;
}

// From src/Resources/0x004ECA10_M2DA_MergePart.cpp
// FUNCTION: 0x004ECA10
bool M2DA::MergePart(G2DA* g2da)
{
    if (g2da == 0) {
        return false;
    }
    int idColumn = g2da->FindColumn(0x66fbc936);
    if (idColumn == 0) {
        for (int row = 0; row < g2da->GetRowCount(); ++row) {
            int rowId;
            if (g2da->GetIntByIndices(row, idColumn, &rowId) == true) {
                int mergedRow = InsertRowForId(rowId);
                if (mergedRow != -1) {
                    g2da->GetRowStruct(row, &unk20[mergedRow]);
                }
            }
        }

        unk44 = unk20.size();
        if (unk40 == 0) {
            unk40 = g2da->GetColumnCount();
        }
        if (unk40 > 0 && unk44 > 0) {
            unk48 = 1;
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
bool M2DA::AddPart(void* g2da, bool reserveRows)
{
    if (g2da != 0) {
        if (((C2DASource*)g2da)->Load()) {
            if (reserveRows) {
                ((G2DA*)g2da)->NumberRows((unsigned int)(vf14() + 1));
            }
            MergePart((G2DA*)g2da);
            return true;
        }
    }
    return false;
}

// From src/Resources/0x004ECBB0_M2DA_AddPartFromResource.cpp
// FUNCTION: 0x004ECBB0
bool M2DA::AddPartFromResource(void* resource, bool reserveRows) {
    std::wstring* name = (std::wstring*)resource;
    int length = name->pad[5];
    if (length != 0) {
        return AddOwnedPart(new G2DA(*name), reserveRows);
    }
    return false;
}

// From src/Resources/0x004ECC90_M2DA_AddMatchingParts.cpp
// FUNCTION: 0x004ECC90
int M2DA::AddMatchingParts(ECBase::ECList<ECBase::ECString>* resourceList, bool reserveRows)
{
    int count = 0;
    unsigned prefixLength;
    if (resourceList != 0 && (prefixLength = ((ECBase::ECString*)&unk4)->unk14) != 0) {
        ECBase::ECList<ECBase::ECString>::Position pos;
        resourceList->ListFrontOrDefault(pos);
        while (pos.second) {
            ECBase::ECString* resource = &resourceList->GetCurrent(pos);
            if (resource->PrefixEqualsNoCase((ECBase::ECString*)&unk4, static_cast<const volatile unsigned&>(prefixLength)) == true &&
                AddPartFromResource((void*)resource, reserveRows)) {
                ++count;
            }
            resourceList->GetNext_0xC(pos);
        }
        return count;
    }
    return -1;
}
