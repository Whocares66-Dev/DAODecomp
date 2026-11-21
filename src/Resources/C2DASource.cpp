#include "../../include/C2DASource.h"

// From src/Resources/0x004EBB70_C2DASource_GetStringByRowIndex.cpp
// FUNCTION: 0x004EBB70
bool C2DASource::GetStringByRowIndex(unsigned int rowIndex, unsigned int columnHash, void* out)
{
    int columnIndex = FindColumn(columnHash);
    if (columnIndex != -1) {
        return GetStringByIndices(rowIndex, columnIndex, out);
    }
    return false;
}

// From src/Resources/0x004EBBB0_C2DASource_GetFloatByRowIndex.cpp
// FUNCTION: 0x004EBBB0
bool C2DASource::GetFloatByRowIndex(unsigned int rowIndex, unsigned int columnHash, void* out)
{
    int columnIndex = FindColumn(columnHash);
    if (columnIndex != -1) {
        return GetFloatByIndices(rowIndex, columnIndex, (float*)out);
    }
    return false;
}

// From src/Resources/0x004EBBF0_C2DASource_FindRowAndColumn.cpp
// FUNCTION: 0x004EBBF0
bool C2DASource::FindRowAndColumn(unsigned int rowId, unsigned int columnHash, int* rowIndex, int* columnIndex)
{
    if (rowIndex != 0 && columnIndex != 0) {
        *rowIndex = FindRow(rowId);
        *columnIndex = FindColumn(columnHash);
        return *rowIndex != -1 && *columnIndex != -1;
    }
    return false;
}

// From src/Resources/0x004EBD50_C2DASource_C2DASource.cpp
// FUNCTION: 0x004EBD50
C2DASource::~C2DASource() {}

// From src/Resources/0x004ECD50_C2DASource_GetIntByRowIndex.cpp
// FUNCTION: 0x004ECD50
bool C2DASource::GetIntByRowIndex(int rowIndex, unsigned int columnHash, int* out)
{
    int columnIndex = FindColumn(columnHash);
    if (columnIndex != -1)
        return GetIntByIndices(rowIndex, columnIndex, out);
    return false;
}

// From src/Resources/0x004ECD90_C2DASource_GetBoolByRowIndex.cpp
// FUNCTION: 0x004ECD90
bool C2DASource::GetBoolByRowIndex(int rowIndex, unsigned int columnHash, unsigned char* out)
{
    int columnIndex = FindColumn(columnHash);
    if (columnIndex != -1) {
        return GetBoolByIndices(rowIndex, columnIndex, out);
    }
    return false;
}
