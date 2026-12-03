#include <intrin.h>
#include <string>
#include "Gff4/Block.h"
#include "Gff4/File.h"
#include "Gff4/GenericRef.h"
#include "StringTable.h"

template <> std::basic_string<wchar_t>::basic_string();

// FUNCTION: 0x004D53E0
unsigned int *Gff4::GenericRef::GetStructReader(unsigned int *out)
{
    int size = a;
    if (size != -1)
    {
        const FileHeader *header = (const FileHeader *)block;
        unsigned int lo = imageSize;
        out[2] = typeIndex;
        unsigned int end = (unsigned int)(header->dataOffset + size);
        out[1] = lo;
        end += (unsigned int)header;
        out[0] = (unsigned int)header;
        out[3] = end;
        lo += (unsigned int)header;
        if ((end > lo) || (end <= (unsigned int)header))
        {
            volatile unsigned int *v = out;
            v[3] = 0;
            v[1] = 0;
            v[0] = 0;
        }
    }
    else
    {
        volatile unsigned int *v = out;
        v[2] = 0;
        v[3] = 0;
        v[1] = 0;
        v[0] = 0;
    }
    return out;
}

// FUNCTION: 0x00702560
void *Gff4::GenericRef::GetWideString(void *outWString)
{
    int result = 0;
    Block *volatile local = 0;
    _ReadWriteBarrier();

    if (block->FindChild(imageSize + 4, (Block **)&(local = 0)))
    {
        reinterpret_cast<void *(__cdecl *)(void *, void *, int)>(&StringTable::GetStringAtOffset)(outWString, local,
                                                                                                  result);
        return outWString;
    }
    ((std::wstring *)outWString)->std::basic_string<wchar_t>::basic_string();
    return outWString;
}

// FUNCTION: 0x007027C0
void Gff4::GenericRef::SetInt32(int value)
{
    File *f = block->file;
    void *child = f->NewInt32Value(&value);
    block->SetChild(imageSize + 4, child);
    value = 5;
    block->WriteUint32(imageSize, (unsigned int *)&value);
}

// FUNCTION: 0x00702800
void Gff4::GenericRef::SetFloat(float value)
{
    void *child;
    {
        File *f = block->file;
        float *pv = &value;
        child = f->NewFloatValue(pv);
    }
    block->SetChild(imageSize + 4, child);
    *(unsigned int *)&value = 8;
    block->WriteUint32(imageSize, (unsigned int *)&value);
}

// FUNCTION: 0x00702840
float Gff4::GenericRef::GetFloat()
{
    Block *local = 0;
    if (block->FindChild(imageSize + 4, &local))
    {
        return *(float *)local->data;
    }
    return 0.0f;
}

// FUNCTION: 0x00702870
int Gff4::GenericRef::GetInt32()
{
    Block *local = 0;
    if (block->FindChild(imageSize + 4, &local))
    {
        return *(int *)local->data;
    }
    return 0;
}

// FUNCTION: 0x00702B80
void Gff4::GenericRef::SetUInt32(unsigned int value)
{
    File *f = block->file;
    void *child = f->NewUInt32Value(&value);
    block->SetChild(imageSize + 4, child);
    value = 4;
    block->WriteUint32(imageSize, &value);
}

#include <wchar.h>
#include "VC8StringOperations.h"

namespace Gff4
{
static __forceinline Block *NewWideStringBlock(File *file, unsigned int count, const wchar_t *text)
{
    return file->NewBlockFwd(14, count, const_cast<wchar_t *>(text));
}
} // namespace Gff4

// FUNCTION: 0x00702AC0
void Gff4::GenericRef::SetWideString(std::wstring value)
{
    Block *owner = block;
    File *file = owner->file;
    const wchar_t *text = value.c_str();
    unsigned int count = wcslen(text) + 1;
    Block *child = NewWideStringBlock(file, count, text);
    block->SetChild(imageSize + 4, child);
    unsigned int type = 14;
    block->WriteUint32(imageSize, &type);
}
