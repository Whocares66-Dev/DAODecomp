#include "PCH/ResourcesPCH.h"
#include "C2DASource.h"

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
