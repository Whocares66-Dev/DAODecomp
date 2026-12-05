// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR-
#include "Fesl/TagFieldReader.h"
#include "Fesl/TxnPacket.h"
#include "DirtySDK/TagField.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Fesl/AllocatorImpl.h"
#include "Fesl/FeslUnknown_00436AA0.h"
#include "ServiceHubImpl.h"

namespace Fesl
{

// From src/ThirdParty_Fesl/0x0041CF20_FUN_0041CF20.cpp
// Writes the entry count, then each key and value.
// FUNCTION: 0x0041CF20
int Fesl::TagFieldReader::vf04(void *output)
{
    TagArchive *archive = static_cast<TagArchive *>(output);
    archive->WriteUInt16(GetCount());
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    AllocatorImpl *allocator = DAT_00C1D9E0;
    char *key = static_cast<char *>(allocator->vf07_Allocate(FUN_0041D1C0(), 2));
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    allocator = DAT_00C1D9E0;
    char *value = static_cast<char *>(allocator->vf07_Allocate(vf1C(), 2));
    unsigned char *it = GetPrefix();
    while (ReadNextField(&it, key, FUN_0041D1C0()))
    {
        archive->WriteString(key);
        GetStringField(key, value, vf1C());
        archive->WriteString(value);
    }
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    DAT_00C1D9E0->vf08_Free(key, 2);
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    DAT_00C1D9E0->vf08_Free(value, 2);
    return archive->stream->error;
}

// FUNCTION: 0x0041D080
int Fesl::TagFieldReader::vf08(void *input)
{
    TagArchive *in = static_cast<TagArchive *>(input);
    unsigned short count = 0;
    in->ReadUInt16(&count);
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    AllocatorImpl *allocator = DAT_00C1D9E0;
    char *key = static_cast<char *>(allocator->vf07_Allocate(FUN_0041D1C0(), 2));
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    allocator = DAT_00C1D9E0;
    char *value = static_cast<char *>(allocator->vf07_Allocate(vf1C(), 2));
    for (unsigned short i = 0; i < count; ++i)
    {
        in->ReadString(key, FUN_0041D1C0());
        in->ReadString(value, vf1C());
        FUN_0041D1D0(key, value);
    }
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    DAT_00C1D9E0->vf08_Free(key, 2);
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    DAT_00C1D9E0->vf08_Free(value, 2);
    return in->stream->error;
}

// Emit the shared inline destructor for independent byte verification.
// FUNCTION: 0x0041D1B0 Fesl::Serializable::~Serializable
#pragma inline_depth(0)
void DestroyFeslUnknown_0041D1B0(Fesl::Serializable *object)
{
    object->Fesl::Serializable::~Serializable();
}
#pragma inline_depth()

// FUNCTION: 0x0041D1C0
unsigned TagFieldReader::FUN_0041D1C0() const
{
    return 128;
}

// FUNCTION: 0x0041D1D0
int TagFieldReader::FUN_0041D1D0(const char *, const char *)
{
    return -901;
}

// FUNCTION: 0x0041D1E0
int TagFieldReader::FUN_0041D1E0(int, int, int)
{
    return -901;
}

// FUNCTION: 0x0041D1F0
int TagFieldReader::FUN_0041D1F0(int)
{
    return -901;
}

// FUNCTION: 0x0041D200
void TagFieldReader::Init(TxnPacket *fields, const char *start, const char *finish)
{
    unsigned char *current;
    char buffer[128];
    owner = fields;
    char *dest = prefix;
    if (start == 0)
        *dest = 0;
    else
        strncpy(dest, start, 32);
    dest = suffix;
    if (finish == 0)
        *dest = 0;
    else
        strncpy(dest, finish, 32);
    count = 0;
    current = GetPrefix();
    while (ReadNextField(&current, buffer, 128))
        ++count;
}

// FUNCTION: 0x0041D2B0
unsigned char *TagFieldReader::GetPrefix() const
{
    return reinterpret_cast<unsigned char *>(owner->GetData());
}

// FUNCTION: 0x0041D2C0
bool TagFieldReader::ReadNextField(unsigned char **input, char *volatile output, unsigned size)
{
    char buffer[256];
    bool result = false;
    unsigned len = strlen(prefix);
    *input = DirtySDK::TagFieldSplit(*input, reinterpret_cast<unsigned char *>(buffer), 256);

    while (*input)
    {
        char *end = 0;
        if (!len || strstr(buffer, prefix) == buffer)
        {
            if (*suffix)
            {
                end = strstr(buffer + strlen(prefix), suffix);
                if (!end)
                    goto next;
            }
            char *start = buffer + len;
            unsigned count;
            if (!*suffix)
                count = strlen(start);
            else
                count = end - start;
            if (count > 0)
            {
                result = true;
                memset(output, 0, size);
                if (!start)
                    *output = 0;
                else
                {
                    if (size < count)
                        count = size;
                    strncpy(output, start, count);
                }
                break;
            }
        }
    next:
        *input = DirtySDK::TagFieldSplit(*input, reinterpret_cast<unsigned char *>(buffer), 256);
    }
    return result;
}

// Folded virtual methods on Fesl::TagFieldReader.
bool TagFieldReader::vf0C() const
{
    return true;
}

unsigned TagFieldReader::GetCount() const
{
    return count;
}

unsigned TagFieldReader::vf14() const
{
    return count;
}

unsigned TagFieldReader::vf1C() const
{
    return 0x80;
}

int TagFieldReader::vf2C(const char *, char)
{
    return -901;
}

int TagFieldReader::vf34(const char *, int)
{
    return -901;
}

int TagFieldReader::vf44(int, int, int)
{
    return -901;
}

void TagFieldReader::vf54(int, int, int, int)
{
}

void TagFieldReader::vf58(TxnPacket *, const char *, const char *)
{
}

} // namespace Fesl
