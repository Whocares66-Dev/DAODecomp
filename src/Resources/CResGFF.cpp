#include "CResGFF.h"
#include <string.h>
#include "Resources.h" // verified class header (tools/adopt.py)
#include "Elem16.h" // verified class header (tools/adopt.py)

void operator delete(void* p);

void operator delete(void* p);

struct Elem12 {
    int a, b, c;
};

void* __cdecl memcpy(void* dst, const void* src, size_t count);

struct CResGFFEntry {
    unsigned int type;
    int a;
    int b;
};

__forceinline unsigned int Count(unsigned int* handle, CResGFF* self, void** bytes)
{
    if (handle) {
        int* field = (int*)self->GetStructField(handle, self->FindFieldIndex(handle, (char*)handle + 4));
        if (field && *field == 15) {
            unsigned int* p = (unsigned int*)self->GetListIndicesPtr(field, (int*)bytes);
            if (p && (unsigned int)*bytes >= 4)
                return *p;
        }
    }
    return 0;
}

// From src/Resources/0x00A361D0_CResGFF_GetStructEntry.cpp
// FUNCTION: 0x00A361D0
void* CResGFF::GetStructEntry(unsigned int* structHandle)
{
    if (structHandle != 0) {
        int* a = unk1C;
        if (a != 0) {
            int* b = unk20;
            if (b != 0) {
                if (*structHandle < (unsigned int)a[3]) {
                    return (void*)((char*)b + *structHandle * 12);
                }
            }
        }
    }
    return 0;
}

// From src/Resources/0x00A36730_CResGFF_AllocFieldData.cpp
// FUNCTION: 0x00A36730
void* CResGFF::AllocFieldData(int oldOffset, unsigned int oldSize, int newSize)
{
    int* piVar1 = unk1C;
    if (piVar1 != 0 && unk38 != 0) {
        int iVar3 = piVar1[9];
        if (iVar3 == (int)(oldSize + oldOffset)) {
            iVar3 = oldOffset;
        }
        int endOff = iVar3 + newSize;
        if ((unsigned)endOff >= (unsigned)unk3C) {
            unk3C = unk10 + iVar3 + newSize;
            unk10 = unk10 + unk10;
            void* dst = ::operator new(unk3C);
            memcpy(dst, unk38, unk1C[9]);
            operator delete(unk38);
            unk38 = (int*)dst;
        }
        if (iVar3 != oldOffset) {
            memcpy((char*)unk38 + iVar3, (char*)unk38 + oldOffset, oldSize);
        }
        unk1C[9] = endOff;
        return (char*)unk38 + iVar3;
    }
    return 0;
}

// From src/Resources/0x00A367E0_CResGFF_AllocFieldIndices.cpp
// FUNCTION: 0x00A367E0
void* CResGFF::AllocFieldIndices(int oldOffset, unsigned int oldSize, int newSize)
{
    int* piVar2 = unk1C;
    if (piVar2 != 0 && unk40 != 0) {
        int iVar4 = piVar2[0xb];
        if (iVar4 == (int)(oldSize + oldOffset)) {
            iVar4 = oldOffset;
        }
        int endOff = iVar4 + newSize;
        if ((unsigned int)endOff >= (unsigned int)unk44) {
            unk44 = unk14 + iVar4 + newSize;
            unk14 = unk14 + unk14;
            void* dst = ::operator new(unk44);
            memcpy(dst, unk40, unk1C[0xb]);
            operator delete(unk40);
            unk40 = (int*)dst;
        }
        if (iVar4 != oldOffset) {
            char* base = (char*)unk40;
            memcpy(base + iVar4, base + oldOffset, oldSize);
            unk48 += oldSize;
        }
        unk1C[0xb] = endOff;
        return (char*)unk40 + iVar4;
    }
    return 0;
}

// From src/Resources/0x00A368A0_CResGFF_AllocListIndices.cpp
// FUNCTION: 0x00A368A0
void* CResGFF::AllocListIndices(int oldOffset, unsigned int oldSize, int newSize)
{
    int* piVar2 = unk1C;
    if (piVar2 != 0 && unk4C != 0) {
        int iVar4 = piVar2[0xd];
        if (iVar4 == (int)(oldSize + oldOffset))
            iVar4 = oldOffset;
        int endOff = iVar4 + newSize;
        if ((unsigned int)endOff >= (unsigned int)unk50) {
            unk50 = unk18 + iVar4 + newSize;
            unk18 = unk18 + unk18;
            void* dst = ::operator new(unk50);
            memcpy(dst, unk4C, unk1C[0xd]);
            operator delete(unk4C);
            unk4C = (int*)dst;
        }
        if (iVar4 != oldOffset) {
            char* base = (char*)unk4C;
            memcpy(base + iVar4, base + oldOffset, oldSize);
            unk54 += oldSize;
        }
        unk1C[0xd] = endOff;
        return (char*)unk4C + iVar4;
    }
    return 0;
}

// From src/Resources/0x00A36960_CResGFF_GetStructType.cpp
// FUNCTION: 0x00A36960
unsigned int CResGFF::GetStructType(unsigned int* structHandle)
{
    unsigned int* entry = (unsigned int*)GetStructEntry(structHandle);
    if (entry == 0) {
        return 0xffffffff;
    }
    return *entry;
}

// From src/Resources/0x00A369A0_CResGFF_GetStructField.cpp
// FUNCTION: 0x00A369A0
void* CResGFF::GetStructField(void* structRef, unsigned int index)
{
    unsigned int* e = (unsigned int*)structRef;
    int* base;
    if (e != 0 && (base = unk28) != 0) {
        unsigned int count = e[2];
        if (index < count) {
            if (count != 1) {
                unsigned int off = e[1] + index * 4;
                int* tbl = unk40;
                if (tbl != 0 && off + 4 <= (unsigned int)unk1C[0xb]) {
                    unsigned int idx = *(unsigned int*)((char*)tbl + off);
                    if (unk1C != 0 && idx < (unsigned int)unk1C[5]) {
                        return (char*)base + idx * 12;
                    }
                }
            } else {
                unsigned int first = e[1];
                if (first < (unsigned int)unk1C[5]) {
                    return (char*)base + first * 12;
                }
            }
        }
    }
    return 0;
}

// From src/Resources/0x00A36A10_CResGFF_GetStructField.cpp
// FUNCTION: 0x00A36A10
void* CResGFF::GetStructField(unsigned int* structHandle, unsigned int index)
{
    int* entry = (int*)GetStructEntry(structHandle);
    int* base;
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
    if (count == 1) {
        first = entry[1];
        if (first >= (unsigned int)unk1C[5])
            goto invalid;
        return (char*)base + first * 12;
    invalid:
        return 0;
    }
    if (unk40 != 0) {
        int* p = unk1C;
        if ((unsigned int)(entry[1] + 4 + index * 4) <= (unsigned int)p[0xb]) {
            unsigned int v = *(unsigned int*)((char*)unk40 + index * 4 + entry[1]);
            if (unk1C != 0 && v < (unsigned int)unk1C[5]) {
                return (char*)base + v * 12;
            }
        }
    }
    return 0;
}

// From src/Resources/0x00A36CF0_CResGFF_GetList.cpp
// FUNCTION: 0x00A36CF0
int CResGFF::GetList(void* outList, unsigned int* structHandle, char* label)
{
    if (outList != 0 && structHandle != 0 && label != 0) {
        unsigned int index = FindFieldIndex(structHandle, label);
        int* fieldEntry = (int*)GetStructField(structHandle, index);
        if (fieldEntry != 0 && *fieldEntry == 0xf) {
            int bytesLeft;
            void* p = GetListIndicesPtr(fieldEntry, &bytesLeft);
            if (p != 0 && (unsigned int)bytesLeft >= 4) {
                *(unsigned int*)outList = *structHandle;
                strncpy((char*)outList + 4, label, 0x10);
                return 1;
            }
        }
    }
    return 0;
}

// From src/Resources/0x00A36E40_CResGFF_GetStruct.cpp
// FUNCTION: 0x00A36E40
int CResGFF::GetStruct(int* outStruct, unsigned int* structHandle, char* label)
{
    if (outStruct != 0 && structHandle != 0 && label != 0) {
        unsigned int index = FindFieldIndex(structHandle, label);
        int* field = (int*)GetStructField(structHandle, index);
        if (field != 0 && *field == 0xe) {
            *outStruct = field[2];
            return 1;
        }
    }
    return 0;
}

// From src/Resources/0x00A36E90_CResGFF_ReadFieldBYTE.cpp
// FUNCTION: 0x00A36E90
unsigned char CResGFF::ReadFieldBYTE(unsigned int* structHandle, char* label, int* success, unsigned char defaultValue)
{
    if (structHandle == 0 || label == 0) {
        *success = 0;
        return defaultValue;
    }
    unsigned int index = FindFieldIndex(structHandle, label);
    int* piVar1 = (int*)GetStructField(structHandle, index);
    if (piVar1 != 0 && *piVar1 == 0) {
        *success = 1;
        return (unsigned char)piVar1[2];
    }
    *success = 0;
    return defaultValue;
}

// From src/Resources/0x00A36F00_CResGFF_ReadFieldWORD.cpp
// FUNCTION: 0x00A36F00
unsigned short CResGFF::ReadFieldWORD(
    unsigned int* structHandle, char* label, int* success, unsigned short defaultValue)
{
    if (structHandle == 0 || label == 0) {
        *success = 0;
        return defaultValue;
    }
    unsigned int index = FindFieldIndex(structHandle, label);
    int* field = (int*)GetStructField(structHandle, index);
    if (field != 0 && *field == 2) {
        *success = 1;
        return *(unsigned short*)(field + 2);
    }
    *success = 0;
    return defaultValue;
}

// From src/Resources/0x00A37050_CResGFF_ReadFieldINT.cpp
// FUNCTION: 0x00A37050
int CResGFF::ReadFieldINT(unsigned int* structHandle, char* label, int* success, int defaultValue)
{
    if (structHandle == 0 || label == 0) {
        *success = 0;
        return defaultValue;
    }
    unsigned int index = FindFieldIndex(structHandle, label);
    int* field = (int*)GetStructField(structHandle, index);
    if (field != 0 && *field == 5) {
        *success = 1;
        return field[2];
    }
    *success = 0;
    return defaultValue;
}

// From src/Resources/0x00A370C0_CResGFF_ReadFieldFLOAT.cpp
// FUNCTION: 0x00A370C0
float CResGFF::ReadFieldFLOAT(unsigned int* structHandle, char* label, int* success, float defaultValue)
{
    if (structHandle == 0 || label == 0) {
        *success = 0;
        return defaultValue;
    }
    unsigned int index = FindFieldIndex(structHandle, label);
    int* field = (int*)GetStructField(structHandle, index);
    if (field != 0 && *field == 8) {
        *success = 1;
        int bits = field[2];
        return *(float*)&bits;
    }
    *success = 0;
    return defaultValue;
}

// From src/Resources/0x00A37730_CResGFF_AddStructField.cpp
// FUNCTION: 0x00A37730
int CResGFF::AddStructField(int* outStructIndex, void* structRef, char* label, unsigned int structType)
{
    if (outStructIndex != 0 && structRef != 0 && label != 0) {
        if (unk60 != 0) {
            GrowBuffers();
        }
        void* field = AddField((unsigned int*)structRef, label, 0xe);
        if (field != 0) {
            unsigned int s = AddStruct(structType);
            if (s != 0xffffffff) {
                ((unsigned int*)field)[2] = s;
                *outStructIndex = (int)s;
                return 1;
            }
        }
    }
    return 0;
}

// From src/Resources/0x00A37960_CResGFF_WriteFieldFLOAT.cpp
// FUNCTION: 0x00A37960
int CResGFF::WriteFieldFLOAT(void* structRef, float value, const char* label)
{
    if (structRef != 0 && label != 0) {
        void* p = 0;
        if (unk60 != 0) {
            GrowBuffers();
        }
        if (unkB0 != 0) {
            unsigned int index = FindFieldIndex((unsigned int*)structRef, (char*)label);
            p = GetStructField((unsigned int*)structRef, index);
        }
        if (p == 0) {
            p = AddField((unsigned int*)structRef, (char*)label, 8);
        }
        if (p != 0) {
            *(int*)((char*)p + 8) = *(int*)&value;
            return 1;
        }
    }
    return 0;
}

// From src/Resources/0x00A379D0_CResGFF_WriteFieldCExoString.cpp
// FUNCTION: 0x00A379D0
int CResGFF::WriteFieldCExoString(void* structRef, const ECBase::ECString& value, char* label)
{
    if (structRef == 0 || label == 0) {
        return 0;
    }
    if (unk60 != 0) {
        GrowBuffers();
    }
    void* f;
    if (unkB0 == 0
        || (f = GetStructField((unsigned int*)structRef, FindFieldIndex((unsigned int*)structRef, label))) == 0) {
        f = AddField((unsigned int*)structRef, label, 10);
        if (f == 0) {
            return 0;
        }
    }
    unsigned int count = value.size();
    unsigned int* data = (unsigned int*)AllocFieldData(-1, 0, count + 4);
    if (data == 0) {
        return 0;
    }
    ((int*)f)[2] = (int)data - (int)unk38;
    *data++ = count;
    memcpy(data, value.ToNarrow().c_str(), count);
    return 1;
}

// From src/Resources/0x00A36280_CResGFF_GrowBuffers.cpp
// FUNCTION: 0x00A36280
void CResGFF::GrowBuffers()
{
    int* n = (int*)::operator new(0x38);
    n[2] = 0;
    n[4] = 0;
    n[6] = 0;
    n[8] = 0;
    n[10] = 0;
    n[12] = 0;
    if (unk1C != 0) {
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
    } else {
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

    int* dst = (int*)new Elem12[unk24];
    if (unk20 != 0) {
        memcpy(dst, unk20, unk1C[3] * 12);
    }
    int* dst00 = (int*)new Elem12[unk2C];
    if (unk28 != 0) {
        memcpy(dst00, unk28, unk1C[5] * 12);
    }
    int* dst01 = (int*)new char[unk34][16];
    if (unk30 != 0) {
        memcpy(dst01, unk30, unk1C[7] * 16);
    }
    int* dst02 = (int*)::operator new(unk3C);
    if (unk38 != 0) {
        memcpy(dst02, unk38, unk1C[9]);
    }
    int* dst03 = (int*)::operator new(unk44);
    if (unk40 != 0) {
        memcpy(dst03, unk40, unk1C[11]);
    }
    int* dst04 = (int*)::operator new(unk50);
    if (unk4C != 0) {
        memcpy(dst04, unk4C, unk1C[13]);
    }
    if (unk60 == 0) {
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
    if (unk1C != 0 && unk20 != 0) {
        unsigned int count = (unsigned int)unk1C[3];
        if (count >= (unsigned int)unk24) {
            unsigned int old = (unsigned int)unk4;
            unk24 = (int)(old + count);
            unk4 = (int)(old * 2);
            CResGFFEntry* dst = new CResGFFEntry[*(volatile int*)&unk24];
            memcpy(dst, unk20, count * 12);
            ::operator delete(unk20);
            unk20 = (int*)dst;
        }
        unk1C[3] = count + 1;
        unsigned int off = count * 12;
        *(unsigned int*)((char*)unk20 + off) = type;
        *(int*)((char*)unk20 + off + 4) = -1;
        *(int*)((char*)unk20 + off + 8) = 0;
        return count;
    }
    return 0xffffffff;
}

// From src/Resources/0x00A36D70_CResGFF_GetListCount.cpp
// FUNCTION: 0x00A36D70
unsigned int CResGFF::GetListCount(void* volatile list)
{
    return Count((unsigned int*)list, this, (void**)&list);
}
