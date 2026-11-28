#include "CResGFF.h"
#include <string.h>
#include "Resources.h"
#include "Elem16.h"
#include <string>
#include "ECBase/ECString.h"
#include "LocString.h"
#include <windows.h>

inline Resources::~Resources()
{
    Release();
}

void operator delete(void *p) throw();

void *__cdecl memcpy(void *dst, const void *src, size_t count);

__forceinline unsigned int Count(unsigned int *handle, CResGFF *self, void **bytes)
{
    if (handle)
    {
        int *field = (int *)self->GetStructField(handle, self->FindFieldIndex(handle, (char *)handle + 4));
        if (field && *field == 15)
        {
            unsigned int *p = (unsigned int *)self->GetListIndicesPtr(field, (int *)bytes);
            if (p && (unsigned int)*bytes >= 4)
                return *p;
        }
    }
    return 0;
}

// From src/Resources/0x00689900_CResGFF_CResGFF.cpp
// FUNCTION: 0x00689900
CResGFF::CResGFF(void *source)
    : unk4(((CResGFF *)source)->unk4), unk8(((CResGFF *)source)->unk8), unkC(((CResGFF *)source)->unkC),
      unk10(((CResGFF *)source)->unk10), unk14(((CResGFF *)source)->unk14), unk18(((CResGFF *)source)->unk18),
      unk1C(((CResGFF *)source)->unk1C), unk20(((CResGFF *)source)->unk20), unk24(((CResGFF *)source)->unk24),
      unk28(((CResGFF *)source)->unk28), unk2C(((CResGFF *)source)->unk2C), unk30(((CResGFF *)source)->unk30),
      unk34(((CResGFF *)source)->unk34), unk38(((CResGFF *)source)->unk38), unk3C(((CResGFF *)source)->unk3C),
      unk40(((CResGFF *)source)->unk40), unk44(((CResGFF *)source)->unk44), unk48(((CResGFF *)source)->unk48),
      unk4C(((CResGFF *)source)->unk4C), unk50(((CResGFF *)source)->unk50), unk54(((CResGFF *)source)->unk54),
      fileType58(((CResGFF *)source)->fileType58), unk5C(((CResGFF *)source)->unk5C), unk60(((CResGFF *)source)->unk60),
      unk64(((CResGFF *)source)->unk64), ref68(((CResGFF *)source)->ref68), resourceAC(((CResGFF *)source)->resourceAC),
      unkB0(((CResGFF *)source)->unkB0)
{
}

// From src/Resources/0x00A36130_CResGFF_CResGFF.cpp
// FUNCTION: 0x00A36130
CResGFF::~CResGFF()
{
    if (unk1C != 0 && unk60 == 0)
    {
        operator delete(unk4C);
        operator delete(unk40);
        operator delete(unk38);
        operator delete(unk30);
        operator delete(unk28);
        operator delete(unk20);
        operator delete(unk1C);
    }
    unk4C = 0;
    unk40 = 0;
    unk38 = 0;
    unk30 = 0;
    unk28 = 0;
    unk20 = 0;
    unk1C = 0;
}

// FUNCTION: 0x00A361B0
int CResGFF::GetRootStruct(unsigned int *structHandle)
{
    if (structHandle == 0)
    {
        return 0;
    }
    *structHandle = 0;
    return 1;
}

// From src/Resources/0x00A361D0_CResGFF_GetStructEntry.cpp
// FUNCTION: 0x00A361D0
void *CResGFF::GetStructEntry(unsigned int *structHandle)
{
    if (structHandle != 0)
    {
        int *a = unk1C;
        if (a != 0)
        {
            int *b = unk20;
            if (b != 0)
            {
                if (*structHandle < (unsigned int)a[3])
                {
                    return (void *)((char *)b + *structHandle * 12);
                }
            }
        }
    }
    return 0;
}

// From src/Resources/0x00A36200_CResGFF_GetFieldDataPtr.cpp
// FUNCTION: 0x00A36200
void *CResGFF::GetFieldDataPtr(void *fieldEntry, int *bytesLeft)
{
    if (fieldEntry != 0 && unk38 != 0)
    {
        unsigned int *e = (unsigned int *)fieldEntry;
        unsigned int limit = ((unsigned int *)unk1C)[9];
        if (e[2] < limit)
        {
            *bytesLeft = limit - e[2];
            unsigned int off = e[2];
            return (void *)((char *)unk38 + off);
        }
    }
    return 0;
}

// From src/Resources/0x00A36240_CResGFF_GetListIndicesPtr.cpp
// FUNCTION: 0x00A36240
void *CResGFF::GetListIndicesPtr(void *fieldEntry, int *bytesLeft)
{
    if (fieldEntry != 0 && unk4C != 0)
    {
        unsigned int *e = (unsigned int *)fieldEntry;
        unsigned int limit = ((unsigned int *)unk1C)[13];
        if (e[2] < limit)
        {
            *bytesLeft = limit - e[2];
            unsigned int off = e[2];
            return (void *)((char *)unk4C + off);
        }
    }
    return 0;
}

// From src/Resources/0x00A36280_CResGFF_GrowBuffers.cpp
// FUNCTION: 0x00A36280
void CResGFF::GrowBuffers()
{
    int *n = (int *)::operator new(0x38);
    n[2] = 0;
    n[4] = 0;
    n[6] = 0;
    n[8] = 0;
    n[10] = 0;
    n[12] = 0;
    if (unk1C != 0)
    {
        n[0] = unk1C[0];
        n[1] = unk1C[1];
        n[3] = unk1C[3];
        unk24 = unk1C[3] + unk4;
        n[5] = unk1C[5];
        unk2C = unk1C[5] + unk8;
        n[7] = unk1C[7];
        unk34 = unk1C[7] + unkC;
        n[9] = unk1C[9];
        unk3C = unk1C[9] + unk10;
        n[11] = unk1C[11];
        unk44 = unk1C[11] + unk14;
        n[13] = unk1C[13];
        unk50 = unk1C[13] + unk18;
    }
    else
    {
        n[0] = 0;
        n[1] = 0;
        n[3] = 0;
        unk24 = 0x6e;
        n[5] = 0;
        unk2C = 0x286;
        n[7] = 0;
        unk34 = 0x62;
        n[9] = 0;
        unk3C = 0x72c;
        n[11] = 0;
        unk44 = 0xfd4;
        n[13] = 0;
        unk50 = 0xfd4;
    }

    int *dst = (int *)new StructEntry[unk24];
    if (unk20 != 0)
    {
        memcpy(dst, unk20, unk1C[3] * 12);
    }
    int *dst00 = (int *)new FieldEntry[unk2C];
    if (unk28 != 0)
    {
        memcpy(dst00, unk28, unk1C[5] * 12);
    }
    int *dst01 = (int *)new char[unk34][16];
    if (unk30 != 0)
    {
        memcpy(dst01, unk30, unk1C[7] * 16);
    }
    int *dst02 = (int *)::operator new(unk3C);
    if (unk38 != 0)
    {
        memcpy(dst02, unk38, unk1C[9]);
    }
    int *dst03 = (int *)::operator new(unk44);
    if (unk40 != 0)
    {
        memcpy(dst03, unk40, unk1C[11]);
    }
    int *dst04 = (int *)::operator new(unk50);
    if (unk4C != 0)
    {
        memcpy(dst04, unk4C, unk1C[13]);
    }
    if (unk60 == 0)
    {
        operator delete(unk4C);
        operator delete(unk40);
        operator delete(unk38);
        operator delete(unk30);
        operator delete(unk28);
        operator delete(unk20);
        operator delete(unk1C);
    }
    unk40 = dst03;
    unk38 = dst02;
    unk1C = n;
    unk4C = dst04;
    unk30 = dst01;
    unk28 = dst00;
    unk20 = dst;
}

// From src/Resources/0x00A36520_CResGFF_AddStruct.cpp
// FUNCTION: 0x00A36520
unsigned int CResGFF::AddStruct(unsigned int type)
{
    if (unk1C != 0 && unk20 != 0)
    {
        unsigned int count = (unsigned int)unk1C[3];
        if (count >= (unsigned int)unk24)
        {
            unsigned int old = (unsigned int)unk4;
            unk24 = (int)(old + count);
            unk4 = (int)(old * 2);
            StructEntry *dst = new StructEntry[*(volatile int *)&unk24];
            memcpy(dst, unk20, count * 12);
            ::operator delete(unk20);
            unk20 = (int *)dst;
        }
        unk1C[3] = count + 1;
        unsigned int off = count * 12;
        *(unsigned int *)((char *)unk20 + off) = type;
        *(int *)((char *)unk20 + off + 4) = -1;
        *(int *)((char *)unk20 + off + 8) = 0;
        return count;
    }
    return 0xffffffff;
}

// FUNCTION: 0x00A365D0
int CResGFF::AddLabel(char *label)
{
    if (unk1C != 0 && unk30 != 0)
    {
        unsigned int uVar1 = (unsigned int)unk1C[7];
        char key[16];
        memset(key, 0, 16);
        strncpy(key, label, 0x10);
        int *k = (int *)key;
        unsigned int uVar5 = uVar1;
        if (uVar1 > 0)
        {
            int *p = (int *)((char *)unk30 + uVar1 * 0x10 - 8);
            do
            {
                if (k[0] == p[-2] && k[1] == p[-1] && k[2] == p[0] && k[3] == p[1])
                {
                    return (int)uVar5 - 1;
                }
                uVar5 = uVar5 - 1;
                p = p - 4;
            } while (uVar5 > 0);
        }
        if (uVar1 >= (unsigned int)unk34)
        {
            int iVar2 = unkC;
            unk34 = iVar2 + (int)uVar1;
            unkC = iVar2 * 2;

            void *dst = new Label[*(volatile int *)&unk34];
            memcpy(dst, unk30, uVar1 << 4);
            ::operator delete(unk30);
            unk30 = (int *)dst;
        }
        unk1C[7] = (int)(uVar1 + 1);
        int *e = (int *)((char *)unk30 + uVar1 * 0x10);
        e[0] = k[0];
        e[1] = k[1];
        e[2] = k[2];
        e[3] = k[3];
        return (int)uVar1;
    }
    return -1;
}

// From src/Resources/0x00A36730_CResGFF_AllocFieldData.cpp
// FUNCTION: 0x00A36730
void *CResGFF::AllocFieldData(int oldOffset, unsigned int oldSize, int newSize)
{
    int *piVar1 = unk1C;
    if (piVar1 != 0 && unk38 != 0)
    {
        int iVar3 = piVar1[9];
        if (iVar3 == (int)(oldSize + oldOffset))
        {
            iVar3 = oldOffset;
        }
        int endOff = iVar3 + newSize;
        if ((unsigned)endOff >= (unsigned)unk3C)
        {
            unk3C = unk10 + iVar3 + newSize;
            unk10 = unk10 + unk10;
            void *dst = ::operator new(unk3C);
            memcpy(dst, unk38, unk1C[9]);
            operator delete(unk38);
            unk38 = (int *)dst;
        }
        if (iVar3 != oldOffset)
        {
            memcpy((char *)unk38 + iVar3, (char *)unk38 + oldOffset, oldSize);
        }
        unk1C[9] = endOff;
        return (char *)unk38 + iVar3;
    }
    return 0;
}

// From src/Resources/0x00A367E0_CResGFF_AllocFieldIndices.cpp
// FUNCTION: 0x00A367E0
void *CResGFF::AllocFieldIndices(int oldOffset, unsigned int oldSize, int newSize)
{
    int *piVar2 = unk1C;
    if (piVar2 != 0 && unk40 != 0)
    {
        int iVar4 = piVar2[0xb];
        if (iVar4 == (int)(oldSize + oldOffset))
        {
            iVar4 = oldOffset;
        }
        int endOff = iVar4 + newSize;
        if ((unsigned int)endOff >= (unsigned int)unk44)
        {
            unk44 = unk14 + iVar4 + newSize;
            unk14 = unk14 + unk14;
            void *dst = ::operator new(unk44);
            memcpy(dst, unk40, unk1C[0xb]);
            operator delete(unk40);
            unk40 = (int *)dst;
        }
        if (iVar4 != oldOffset)
        {
            char *base = (char *)unk40;
            memcpy(base + iVar4, base + oldOffset, oldSize);
            unk48 += oldSize;
        }
        unk1C[0xb] = endOff;
        return (char *)unk40 + iVar4;
    }
    return 0;
}

// From src/Resources/0x00A368A0_CResGFF_AllocListIndices.cpp
// FUNCTION: 0x00A368A0
void *CResGFF::AllocListIndices(int oldOffset, unsigned int oldSize, int newSize)
{
    int *piVar2 = unk1C;
    if (piVar2 != 0 && unk4C != 0)
    {
        int iVar4 = piVar2[0xd];
        if (iVar4 == (int)(oldSize + oldOffset))
            iVar4 = oldOffset;
        int endOff = iVar4 + newSize;
        if ((unsigned int)endOff >= (unsigned int)unk50)
        {
            unk50 = unk18 + iVar4 + newSize;
            unk18 = unk18 + unk18;
            void *dst = ::operator new(unk50);
            memcpy(dst, unk4C, unk1C[0xd]);
            operator delete(unk4C);
            unk4C = (int *)dst;
        }
        if (iVar4 != oldOffset)
        {
            char *base = (char *)unk4C;
            memcpy(base + iVar4, base + oldOffset, oldSize);
            unk54 += oldSize;
        }
        unk1C[0xd] = endOff;
        return (char *)unk4C + iVar4;
    }
    return 0;
}

// From src/Resources/0x00A36960_CResGFF_GetStructType.cpp
// FUNCTION: 0x00A36960
unsigned int CResGFF::GetStructType(unsigned int *structHandle)
{
    unsigned int *entry = (unsigned int *)GetStructEntry(structHandle);
    if (entry == 0)
    {
        return 0xffffffff;
    }
    return *entry;
}

// FUNCTION: 0x00A36980
unsigned int CResGFF::GetStructFieldCount(void *structEntry)
{
    if (structEntry == 0)
    {
        return 0xffffffff;
    }
    return *(unsigned int *)((char *)structEntry + 8);
}

// From src/Resources/0x00A369A0_CResGFF_GetStructField.cpp
// FUNCTION: 0x00A369A0
void *CResGFF::GetStructField(void *structRef, unsigned int index)
{
    unsigned int *e = (unsigned int *)structRef;
    int *base;
    if (e != 0 && (base = unk28) != 0)
    {
        unsigned int count = e[2];
        if (index < count)
        {
            if (count != 1)
            {
                unsigned int off = e[1] + index * 4;
                int *tbl = unk40;
                if (tbl != 0 && off + 4 <= (unsigned int)unk1C[0xb])
                {
                    unsigned int idx = *(unsigned int *)((char *)tbl + off);
                    if (unk1C != 0 && idx < (unsigned int)unk1C[5])
                    {
                        return (char *)base + idx * 12;
                    }
                }
            }
            else
            {
                unsigned int first = e[1];
                if (first < (unsigned int)unk1C[5])
                {
                    return (char *)base + first * 12;
                }
            }
        }
    }
    return 0;
}

// From src/Resources/0x00A36A10_CResGFF_GetStructField.cpp
// FUNCTION: 0x00A36A10
void *CResGFF::GetStructField(unsigned int *structHandle, unsigned int index)
{
    int *entry = (int *)GetStructEntry(structHandle);
    int *base;
    unsigned int count;
    unsigned int first;
    if (entry == 0)
        goto invalid;
    base = unk28;
    if (base == 0)
        goto invalid;
    count = entry[2];
    if (index >= count)
        goto invalid;
    if (count == 1)
    {
        first = entry[1];
        if (first >= (unsigned int)unk1C[5])
            goto invalid;
        return (char *)base + first * 12;
    invalid:
        return 0;
    }
    if (unk40 != 0)
    {
        int *p = unk1C;
        if ((unsigned int)(entry[1] + 4 + index * 4) <= (unsigned int)p[0xb])
        {
            unsigned int v = *(unsigned int *)((char *)unk40 + index * 4 + entry[1]);
            if (unk1C != 0 && v < (unsigned int)unk1C[5])
            {
                return (char *)base + v * 12;
            }
        }
    }
    return 0;
}

// From src/Resources/0x00A36A90_CResGFF_FindFieldIndex.cpp
// FUNCTION: 0x00A36A90
unsigned int CResGFF::FindFieldIndex(unsigned int *structHandle, char *label)
{
    char name[16];
    if (label == 0 || unk30 == 0)
    {
        return 0xffffffff;
    }
    memset(name, 0, 16);
    strncpy(name, label, 0x10);
    void *structEntry = GetStructEntry(structHandle);
    unsigned int count = GetStructFieldCount(structEntry);
    unsigned int index;
    for (index = 0; index < count; index++)
    {
        void *field = GetStructField(structEntry, index);
        if (field == 0)
        {
            return 0xffffffff;
        }
        unsigned int fi = *(unsigned int *)((char *)field + 4);
        if (fi >= (unsigned int)unk1C[7])
        {
            return 0xffffffff;
        }
        int *p = (int *)(fi * 0x10 + (char *)unk30);
        int *n = (int *)name;
        if (n[0] == p[0] && n[1] == p[1] && n[2] == p[2] && n[3] == p[3])
        {
            return index;
        }
    }
    return 0xffffffff;
}

// From src/Resources/0x00A36B90_CResGFF_AddField.cpp
// FUNCTION: 0x00A36B90
void *CResGFF::AddField(unsigned int *structHandle, char *label, unsigned int type)
{
    if (label == 0)
    {
        return 0;
    }
    int *entry = (int *)GetStructEntry(structHandle);
    if (entry == 0)
    {
        return 0;
    }
    int count = unk1C[5];
    if ((unsigned int)count >= (unsigned int)unk2C)
    {
        unk2C = unk8 + count;
        unk8 *= 2;
        FieldEntry *dst = new FieldEntry[unk2C];
        memcpy(dst, unk28, count * 12);
        operator delete(unk28);
        unk28 = (int *)dst;
    }
    unk1C[5] = count + 1;
    int ebx = entry[2];
    if (ebx == 0)
    {
        entry[1] = (int)count;
    }
    else
    {
        void *p;
        if (ebx == 1)
        {
            p = AllocFieldIndices(-1, 0, 8);
            if (p == 0)
            {
                return 0;
            }
            *(int *)p = entry[1];
        }
        else
        {
            int oldOff = entry[1];
            unsigned int oldSize = ebx * 4;
            p = AllocFieldIndices(oldOff, oldSize, oldSize + 4);
            if (p == 0)
            {
                return 0;
            }
        }
        ((int *)p)[ebx] = (int)count;
        entry[1] = (int)p - (int)unk40;
    }
    entry[2] = ebx + 1;
    int lbl = AddLabel(label);
    unsigned int off = count * 12;
    *(int *)((char *)unk28 + off + 4) = lbl;
    *(unsigned int *)((char *)unk28 + off) = type;
    *(int *)((char *)unk28 + off + 8) = -1;
    return (char *)unk28 + off;
}

// From src/Resources/0x00A36CB0_CResGFF_GetFieldType.cpp
// FUNCTION: 0x00A36CB0
int CResGFF::GetFieldType(void *structRef, unsigned int label, int index)
{
    if (label != 0)
    {
        index = FindFieldIndex((unsigned int *)(structRef), (char *)label);
    }
    int *field = (int *)GetStructField((unsigned int *)structRef, index);
    if (field == 0)
    {
        return -1;
    }
    return *field;
}

// From src/Resources/0x00A36CF0_CResGFF_GetList.cpp
// FUNCTION: 0x00A36CF0
int CResGFF::GetList(void *outList, unsigned int *structHandle, char *label)
{
    if (outList != 0 && structHandle != 0 && label != 0)
    {
        unsigned int index = FindFieldIndex(structHandle, label);
        int *fieldEntry = (int *)GetStructField(structHandle, index);
        if (fieldEntry != 0 && *fieldEntry == 0xf)
        {
            int bytesLeft;
            void *p = GetListIndicesPtr(fieldEntry, &bytesLeft);
            if (p != 0 && (unsigned int)bytesLeft >= 4)
            {
                *(unsigned int *)outList = *structHandle;
                strncpy((char *)outList + 4, label, 0x10);
                return 1;
            }
        }
    }
    return 0;
}

// From src/Resources/0x00A36D70_CResGFF_GetListCount.cpp
// FUNCTION: 0x00A36D70
unsigned int CResGFF::GetListCount(void *volatile list)
{
    return Count((unsigned int *)list, this, (void **)&list);
}

// From src/Resources/0x00A36DC0_CResGFF_GetListElement.cpp
// FUNCTION: 0x00A36DC0
int CResGFF::GetListElement(unsigned int *outStruct, void *list, unsigned int index)
{
    int bytesLeft;
    unsigned int *puVar2;
    int *fieldEntry;
    if (outStruct != 0 && list != 0)
    {
        unsigned int fieldIndex = FindFieldIndex((unsigned int *)(list), (char *)list + 4);
        fieldEntry = (int *)GetStructField((unsigned int *)list, fieldIndex);
        if (fieldEntry != 0 && *fieldEntry == 0xf)
        {
            puVar2 = (unsigned int *)GetListIndicesPtr(fieldEntry, &bytesLeft);
            if (puVar2 != 0 && (unsigned int)bytesLeft >= index * 4 + 8)
            {
                unsigned int element = puVar2[index + 1];
                if (index < puVar2[0] && element < (unsigned int)unk1C[3])
                {
                    outStruct[0] = element;
                    return 1;
                }
            }
        }
    }
    return 0;
}

// From src/Resources/0x00A36E40_CResGFF_GetStruct.cpp
// FUNCTION: 0x00A36E40
int CResGFF::GetStruct(int *outStruct, unsigned int *structHandle, char *label)
{
    if (outStruct != 0 && structHandle != 0 && label != 0)
    {
        unsigned int index = FindFieldIndex(structHandle, label);
        int *field = (int *)GetStructField(structHandle, index);
        if (field != 0 && *field == 0xe)
        {
            *outStruct = field[2];
            return 1;
        }
    }
    return 0;
}

// From src/Resources/0x00A36E90_CResGFF_ReadFieldBYTE.cpp
// FUNCTION: 0x00A36E90
unsigned char CResGFF::ReadFieldBYTE(unsigned int *structHandle, char *label, int *success, unsigned char defaultValue)
{
    if (structHandle == 0 || label == 0)
    {
        *success = 0;
        return defaultValue;
    }
    unsigned int index = FindFieldIndex(structHandle, label);
    int *piVar1 = (int *)GetStructField(structHandle, index);
    if (piVar1 != 0 && *piVar1 == 0)
    {
        *success = 1;
        return (unsigned char)piVar1[2];
    }
    *success = 0;
    return defaultValue;
}

// From src/Resources/0x00A36F00_CResGFF_ReadFieldWORD.cpp
// FUNCTION: 0x00A36F00
unsigned short CResGFF::ReadFieldWORD(unsigned int *structHandle, char *label, int *success,
                                      unsigned short defaultValue)
{
    if (structHandle == 0 || label == 0)
    {
        *success = 0;
        return defaultValue;
    }
    unsigned int index = FindFieldIndex(structHandle, label);
    int *field = (int *)GetStructField(structHandle, index);
    if (field != 0 && *field == 2)
    {
        *success = 1;
        return *(unsigned short *)(field + 2);
    }
    *success = 0;
    return defaultValue;
}

// From src/Resources/0x00A36F70_CResGFF_ReadFieldSHORT.cpp
// FUNCTION: 0x00A36F70
short CResGFF::ReadFieldSHORT(void *structRef, char *label, int *success, short defaultValue)
{
    if (structRef == 0 || label == 0)
    {
        *success = 0;
        return defaultValue;
    }
    unsigned int index = FindFieldIndex((unsigned int *)(structRef), label);
    int *piVar1 = (int *)GetStructField((unsigned int *)structRef, index);
    if (piVar1 != 0 && *piVar1 == 3)
    {
        *success = 1;
        return (short)piVar1[2];
    }
    *success = 0;
    return defaultValue;
}

// From src/Resources/0x00A36FE0_CResGFF_ReadFieldDWORD.cpp
// FUNCTION: 0x00A36FE0
unsigned int CResGFF::ReadFieldDWORD(void *structRef, char *label, int *success, unsigned int defaultValue)
{
    if (structRef == 0 || label == 0)
    {
        *success = 0;
        return defaultValue;
    }
    unsigned int index = FindFieldIndex((unsigned int *)(structRef), label);
    int *field = (int *)GetStructField((unsigned int *)structRef, index);
    if (field != 0 && *field == 4)
    {
        *success = 1;
        return field[2];
    }
    *success = 0;
    return defaultValue;
}

// From src/Resources/0x00A37050_CResGFF_ReadFieldINT.cpp
// FUNCTION: 0x00A37050
int CResGFF::ReadFieldINT(unsigned int *structHandle, char *label, int *success, int defaultValue)
{
    if (structHandle == 0 || label == 0)
    {
        *success = 0;
        return defaultValue;
    }
    unsigned int index = FindFieldIndex(structHandle, label);
    int *field = (int *)GetStructField(structHandle, index);
    if (field != 0 && *field == 5)
    {
        *success = 1;
        return field[2];
    }
    *success = 0;
    return defaultValue;
}

// From src/Resources/0x00A370C0_CResGFF_ReadFieldFLOAT.cpp
// FUNCTION: 0x00A370C0
float CResGFF::ReadFieldFLOAT(unsigned int *structHandle, char *label, int *success, float defaultValue)
{
    if (structHandle == 0 || label == 0)
    {
        *success = 0;
        return defaultValue;
    }
    unsigned int index = FindFieldIndex(structHandle, label);
    int *field = (int *)GetStructField(structHandle, index);
    if (field != 0 && *field == 8)
    {
        *success = 1;
        int bits = field[2];
        return *(float *)&bits;
    }
    *success = 0;
    return defaultValue;
}

// From src/Resources/0x00A371F0_CResGFF_ReadFieldCExoString.cpp
// FUNCTION: 0x00A371F0
ECBase::ECString CResGFF::ReadFieldCExoString(void *structRef, const char *label, int *success,
                                              const ECBase::ECString &defaultValue)
{
    void *structHandle = *(void *volatile *)&structRef;
    if (structHandle != 0 && label != 0)
    {
        unsigned int idx = FindFieldIndex((unsigned int *)structHandle, (char *)label);
        int *fieldEntry = (int *)GetStructField((unsigned int *)structHandle, idx);
        if (fieldEntry != 0 && *fieldEntry == 10)
        {
            unsigned int *puVar2 = (unsigned int *)GetFieldDataPtr(fieldEntry, (int *)&structRef);
            if (puVar2 != 0 && (unsigned int)structRef >= 4)
            {
                unsigned int len = *puVar2;
                if ((unsigned int)structRef < len + 4)
                {
                    *success = 0;
                    return defaultValue;
                }
                *success = 1;
                return ECBase::ECString((char *)(puVar2 + 1), len);
            }
            *success = 0;
            return defaultValue;
        }
        *success = 0;
        return defaultValue;
    }
    *success = 0;
    return defaultValue;
}

// FUNCTION: 0x00A37300
LocString CResGFF::ReadFieldCExoLocString(unsigned int *structRef, char *label, int *success,
                                          const LocString &defaultValue)
{
    LocString local;
    if (!structRef || !label)
    {
        *success = 0;
        return defaultValue;
    }
    unsigned index = FindFieldIndex(structRef, label);
    int *field = (int *)GetStructField(structRef, index);
    if (!field || *field != 12)
    {
        *success = 0;
        return defaultValue;
    }
    field = (int *)GetFieldDataPtr(field, (int *)&label);
    if (!field || (unsigned)label < 4)
    {
        *success = 0;
        return defaultValue;
    }
    unsigned size = (unsigned)*field + 4;
    if ((unsigned)label < size)
    {
        *success = 0;
        return defaultValue;
    }
    char *p = (char *)field;
    p += 4;
    local.unk04 = *(int *)p;
    p += 4;
    unsigned count = *(unsigned *)p;
    p += 4;
    if (count > 0)
    {
        p += 4;
        unsigned n = *(unsigned *)p;
        local.SetText(ECBase::ECString(p + 4, n));
    }
    *success = 1;
    return local;
}

// From src/Resources/0x00A374F0_CResGFF_ReadFieldVOID.cpp
// FUNCTION: 0x00A374F0
void *CResGFF::ReadFieldVOID(void *structRef, void *buffer, unsigned int bufferSize, char *label, int *success,
                             void *defaultValue)
{
    if (structRef == 0 || label == 0 || buffer == 0)
    {
        *success = 0;
        return defaultValue;
    }
    unsigned int index = FindFieldIndex((unsigned int *)(structRef), label);
    unsigned int *fieldEntry = (unsigned int *)GetStructField((unsigned int *)structRef, index);
    if (fieldEntry == 0 || *fieldEntry != 0xd)
    {
        *success = 0;
        return defaultValue;
    }
    unsigned int bytesLeft;
    unsigned int *p = (unsigned int *)GetFieldDataPtr(fieldEntry, (int *)&bytesLeft);
    if (p == 0 || bytesLeft < 4)
    {
        *success = 0;
        return defaultValue;
    }
    unsigned int n = *p;
    if (bytesLeft < n + 4)
    {
        *success = 0;
        return defaultValue;
    }
    *success = 1;
    if (n >= bufferSize)
        n = bufferSize;
    memcpy(buffer, p + 1, n);
    return buffer;
}

// FUNCTION: 0x00A375C0
int CResGFF::AddList(void *outListRef, void *structRef, char *label)
{
    if (outListRef != 0 && structRef != 0 && label != 0)
    {
        if (unk60 != 0)
        {
            GrowBuffers();
        }
        void *p = AddField((unsigned int *)(structRef), label, 0xf);
        unsigned int *puVar2 = 0;
        if (p != 0)
        {
            puVar2 = (unsigned int *)AllocListIndices(*(int *)((char *)p + 8), 0, 4);
        }
        if (puVar2 == 0)
        {
            return 0;
        }
        *(int *)((char *)p + 8) = (int)puVar2 - (int)unk4C;
        *puVar2 = 0;
        *(unsigned int *)outListRef = *(unsigned int *)structRef;
        strncpy((char *)outListRef + 4, label, 0x10);
        return 1;
    }
    return 0;
}

// From src/Resources/0x00A37650_CResGFF_AddListElement.cpp
// FUNCTION: 0x00A37650
int CResGFF::AddListElement(int *outStructIndex, void *listRef, unsigned int structType)
{
    unsigned int pvVar1 = (unsigned int)listRef;
    if (pvVar1 == 0 || outStructIndex == 0)
    {
        return 0;
    }
    if (unk60 != 0)
    {
        GrowBuffers();
    }
    int *fieldEntry = (int *)GetStructField((unsigned int *)pvVar1,
                                            FindFieldIndex((unsigned int *)((void *)pvVar1), (char *)pvVar1 + 4));
    if (fieldEntry == 0 || *fieldEntry != 0xf)
    {
        return 0;
    }
    int *piVar4 = (int *)GetListIndicesPtr(fieldEntry, (int *)&listRef);
    if (piVar4 == 0 || (unsigned int)listRef < 4)
    {
        return 0;
    }
    int n = *piVar4;
    unsigned int need = (unsigned int)(n * 4 + 4);
    if ((unsigned int)listRef < need)
    {
        return 0;
    }
    int oldOff = fieldEntry[2];
    int *newList = (int *)AllocListIndices(oldOff, need, n * 4 + 8);
    if (newList == 0)
    {
        return 0;
    }
    fieldEntry[2] = (int)newList - (int)unk4C;
    unsigned int r = AddStruct(structType);
    *outStructIndex = (int)r;
    if (r == 0xffffffff)
    {
        return 0;
    }
    *newList = n + 1;
    newList[n + 1] = *outStructIndex;
    return 1;
}

// From src/Resources/0x00A37730_CResGFF_AddStructField.cpp
// FUNCTION: 0x00A37730
int CResGFF::AddStructField(int *outStructIndex, void *structRef, char *label, unsigned int structType)
{
    if (outStructIndex != 0 && structRef != 0 && label != 0)
    {
        if (unk60 != 0)
        {
            GrowBuffers();
        }
        void *field = AddField((unsigned int *)structRef, label, 0xe);
        if (field != 0)
        {
            unsigned int s = AddStruct(structType);
            if (s != 0xffffffff)
            {
                ((unsigned int *)field)[2] = s;
                *outStructIndex = (int)s;
                return 1;
            }
        }
    }
    return 0;
}

// From src/Resources/0x00A377A0_CResGFF_WriteFieldBYTE.cpp
// FUNCTION: 0x00A377A0
int CResGFF::WriteFieldBYTE(void *structRef, unsigned char value, char *label)
{
    if (structRef != 0 && label != 0)
    {
        if (unk60 != 0)
        {
            GrowBuffers();
        }
        void *f = 0;
        if (unkB0 != 0)
        {
            unsigned int index = FindFieldIndex((unsigned int *)(structRef), label);
            f = GetStructField((unsigned int *)structRef, index);
        }
        if (f == 0)
        {
            f = AddField((unsigned int *)(structRef), label, 0);
            if (f == 0)
            {
                return 0;
            }
        }
        *(unsigned int *)((char *)f + 8) = value;
        return 1;
    }
    return 0;
}

// From src/Resources/0x00A37810_CResGFF_WriteFieldWORD.cpp
// FUNCTION: 0x00A37810
int CResGFF::WriteFieldWORD(void *structRef, unsigned short value, char *label)
{
    void *p;
    if (structRef != 0 && label != 0)
    {
        if (unk60 != 0)
        {
            GrowBuffers();
        }
        if (unkB0 != 0)
        {
            unsigned int index = FindFieldIndex((unsigned int *)(structRef), label);
            p = GetStructField((unsigned int *)structRef, index);
            if (p != 0)
            {
                goto store;
            }
        }
        p = AddField((unsigned int *)(structRef), label, 2);
        if (p != 0)
        {
        store:
            ((int *)p)[2] = value;
            return 1;
        }
    }
    return 0;
}

// From src/Resources/0x00A37880_CResGFF_WriteFieldDWORD.cpp
// FUNCTION: 0x00A37880
int CResGFF::WriteFieldDWORD(void *structRef, unsigned int value, const char *label)
{
    if (structRef != 0 && label != 0)
    {
        if (unk60 != 0)
        {
            GrowBuffers();
        }
        void *p = 0;
        if (unkB0 != 0)
        {
            unsigned int index = FindFieldIndex((unsigned int *)(structRef), (char *)(label));
            p = GetStructField((unsigned int *)structRef, index);
        }
        if (p == 0)
        {
            p = AddField((unsigned int *)(structRef), (char *)(label), 4);
        }
        if (p != 0)
        {
            *(unsigned int *)((char *)p + 8) = value;
            return 1;
        }
    }
    return 0;
}

// From src/Resources/0x00A378F0_CResGFF_WriteFieldINT.cpp
// FUNCTION: 0x00A378F0
int CResGFF::WriteFieldINT(void *structRef, int value, char *label)
{
    void *p;
    if (structRef != 0 && label != 0)
    {
        if (unk60 != 0)
        {
            GrowBuffers();
        }
        if (unkB0 != 0)
        {
            unsigned int index = FindFieldIndex((unsigned int *)(structRef), label);
            p = GetStructField((unsigned int *)structRef, index);
            if (p != 0)
            {
                goto store;
            }
        }
        p = AddField((unsigned int *)(structRef), label, 5);
        if (p != 0)
        {
        store:
            ((int *)p)[2] = value;
            return 1;
        }
    }
    return 0;
}

// From src/Resources/0x00A37960_CResGFF_WriteFieldFLOAT.cpp
// FUNCTION: 0x00A37960
int CResGFF::WriteFieldFLOAT(void *structRef, float value, const char *label)
{
    if (structRef != 0 && label != 0)
    {
        void *p = 0;
        if (unk60 != 0)
        {
            GrowBuffers();
        }
        if (unkB0 != 0)
        {
            unsigned int index = FindFieldIndex((unsigned int *)structRef, (char *)label);
            p = GetStructField((unsigned int *)structRef, index);
        }
        if (p == 0)
        {
            p = AddField((unsigned int *)structRef, (char *)label, 8);
        }
        if (p != 0)
        {
            *(int *)((char *)p + 8) = *(int *)&value;
            return 1;
        }
    }
    return 0;
}

// From src/Resources/0x00A379D0_CResGFF_WriteFieldCExoString.cpp
// FUNCTION: 0x00A379D0
int CResGFF::WriteFieldCExoString(void *structRef, const ECBase::ECString &value, char *label)
{
    if (structRef == 0 || label == 0)
    {
        return 0;
    }
    if (unk60 != 0)
    {
        GrowBuffers();
    }
    void *f;
    if (unkB0 == 0 ||
        (f = GetStructField((unsigned int *)structRef, FindFieldIndex((unsigned int *)structRef, label))) == 0)
    {
        f = AddField((unsigned int *)structRef, label, 10);
        if (f == 0)
        {
            return 0;
        }
    }
    unsigned int count = value.size();
    unsigned int *data = (unsigned int *)AllocFieldData(-1, 0, count + 4);
    if (data == 0)
    {
        return 0;
    }
    ((int *)f)[2] = (int)data - (int)unk38;
    *data++ = count;
    memcpy(data, value.ToNarrow().c_str(), count);
    return 1;
}

#include "CResRef.h"
#include "dao_vc8_intrin.h"

// FUNCTION: 0x00A37130
ResRef *CResGFF::ReadFieldCResRef(ResRef *result, unsigned int *structRef, char *label, int *success,
                                  const CResRef &defaultValue)
{
    if (structRef == 0 || label == 0)
    {
        *success = 0;
        goto copy;
    }
    {
        unsigned int index = FindFieldIndex(structRef, label);
        FieldEntry *fieldEntry = static_cast<FieldEntry *>(GetStructField(structRef, index));
        if (fieldEntry == 0 || fieldEntry->type != 0xb)
        {
            *success = 0;
            goto copy;
        }
        union {
            unsigned int bytesLeft;
            unsigned char length;
        } data;
        unsigned char *p = (unsigned char *)GetFieldDataPtr(fieldEntry, (int *)&data.bytesLeft);
        if (p == 0 || data.bytesLeft < 1)
        {
            *success = 0;
            goto copy;
        }
        unsigned char length = *p;
        unsigned int left = data.bytesLeft;
        data.length = length;
        if (left < (unsigned int)length + 1)
        {
            *success = 0;
            goto copy;
        }
        _ReadWriteBarrier();
        *success = 1;
        result->Set((const char *)(p + 1), data.length);
        return result;
    }
copy:
    memcpy(result, &defaultValue, sizeof(defaultValue));
    return result;
}
