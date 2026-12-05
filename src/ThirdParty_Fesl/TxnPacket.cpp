// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT /GR-
#include "Fesl/Debug.h"
#include "Fesl/TxnPacket.h"
#include "Fesl/RankingService.h"
#include "Fesl/AllocatorImpl.h"
#include "Fesl/DebugImpl.h"
#include "Fesl/AriesConnection.h"
#include "Fesl/FrameworkParameters.h"
#include "Fesl/TitleParametersImpl.h"
#include "DirtySDK/TagField.h"
#include "DirtySDK/Util.h"
#include <intrin.h>
#include <stdio.h>
#include <string.h>

static const unsigned char s_hexHi[] = "0000000000000000111111111111111122222222222222223333333333333333"
                                       "4444444444444444555555555555555566666666666666667777777777777777"
                                       "88888888888888889999999999999999aaaaaaaaaaaaaaaabbbbbbbbbbbbbbbb"
                                       "ccccccccccccccccddddddddddddddddeeeeeeeeeeeeeeeeffffffffffffffff";

static const unsigned char s_hexLo[] = "0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef"
                                       "0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef"
                                       "0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef"
                                       "0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef";

extern const unsigned char DAT_00ae1108[256] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38,
    0x39, 0x01, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4A, 0x4B,
    0x4C, 0x4D, 0x4E, 0x4F, 0x50, 0x51, 0x52, 0x53, 0x54, 0x55, 0x56, 0x57, 0x58, 0x59, 0x5A, 0x00, 0x00, 0x00, 0x00,
    0x5F, 0x00, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4A, 0x4B, 0x4C, 0x4D, 0x4E, 0x4F, 0x50, 0x51,
    0x52, 0x53, 0x54, 0x55, 0x56, 0x57, 0x58, 0x59, 0x5A, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};

extern char DAT_00bf1482;

int FUN_0041E160(unsigned value);

void FUN_00420510(int count, const char *input, char *output); // 0x00420510, src/ThirdParty_Fesl/Base64.cpp

extern const char DAT_00AE3BB0[];

extern const char DAT_00AE3BB8[];

namespace Fesl
{
static __forceinline unsigned GetFragmentationSize()
{
    TitleParametersImpl *parameters = DAT_00C1DA08;
    return static_cast<const FrameworkParameters *>(parameters->GetFrameworkParameters())->GetPacketFragmentationSize();
}

__forceinline bool TxnPacket::HasChunks() const
{
    return first != 0 && first != last;
}

__forceinline unsigned TxnPacket::GetSize() const
{
    if (length == 0)
        return capacity;
    return length;
}

__forceinline bool TxnPacket::Chunk::RemoveFromChain(TxnPacket *owner, const char *key)
{
    Chunk *node = this;
    do
    {
        char *field = owner->first->Data();
        if (DirtySDK::TagFieldFind(field, key))
        {
            DirtySDK::TagFieldDelete(field, key);
            return true;
        }
        node = node->next;
    } while (node);
    return false;
}

// FUNCTION: 0x0041F8D0
TxnPacket &TxnPacket::operator=(const TxnPacket &other)
{
    if (this != &other)
    {
        value = other.value;
        capacity = other.capacity;
        length = other.length;
        messageType = other.messageType;
        flags = other.GetFlags();
        status = other.status;
        transactionId = other.GetUnk24();
        if (other.first)
        {
            data = other.data;
            first = const_cast<Chunk *volatile &>(other.first);
            last = other.last;
            chunkCount = other.chunkCount;
        }
        else
        {
            data = other.data;
            last = 0;
            first = 0;
            chunkCount = 1;
        }
        chunkCount = other.chunkCount;
        ownsChunks = false;
        packetMode = other.GetUnk28();
        encrypted = other.encrypted;
    }
    return *this;
}

// FUNCTION: 0x0041F960
void TxnPacket::Reset()
{
    Chunk *p = first;
    if (p)
    {
        if (ownsChunks == 1)
        {
            do
            {
                Chunk *next = p->next;
                if (!DAT_00C1D9E0)
                    printf("no FESL allocator defined\n");
                DAT_00C1D9E0->vf08_Free(p, 3);
                p = next;
            } while (p);
        }
        chunkCount = 0;
        data = 0;
        last = 0;
        first = 0;
        ownsChunks = 0;
    }
}

// FUNCTION: 0x0041F9C0
unsigned TxnPacket::FUN_0041F9C0(unsigned offset, unsigned size)
{
    unsigned n;
    if (!offset)
    {
        n = GetFragmentationSize();
        if (size > n)
            return (size / n + 1) * n;
    }
    if (offset)
    {
        offset += GetFragmentationSize();
        _ReadWriteBarrier();
        return offset;
    }
    return n;
}

// FUNCTION: 0x0041FA20
void TxnPacket::FUN_0041FA20(size_t size)
{
    if (first)
    {
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        Chunk *node = (Chunk *)DAT_00C1D9E0->vf07_Allocate(size + 12, 3);
        node->next = 0;
        node->size = size;
        node->used = 0;
        last->next = node;
        last = node;
        data = node->Data();
        memset(node + 1, 0, size);
        capacity += size;
        ++chunkCount;
    }
}

// FUNCTION: 0x0041FA90
void TxnPacket::FUN_0041FA90(unsigned size)
{
    if (!size)
        size = GetFragmentationSize();
    capacity = size;
    length = 0;
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    first = static_cast<Chunk *>(DAT_00C1D9E0->vf07_Allocate(capacity + sizeof(Chunk), 3));
    last = first;
    first->next = 0;
    first->size = capacity;
    first->used = 0;
    data = first->Data();
    chunkCount = 1;
    ownsChunks = true;
    if (data)
        *data = 0;
}

// FUNCTION: 0x0041FB30
void TxnPacket::FUN_0041FB30()
{
    Chunk *node = first;
    if (node && node != last)
    {
        _ReadWriteBarrier();
        while (node)
        {
            _ReadWriteBarrier();
            Chunk *next = node->next;
            if (next == last)
            {
                if (ownsChunks)
                    Allocator::GetInstance()->vf08_Free(next, 3);
                last = node;
                node->next = 0;
                data = last->Data();
                --chunkCount;
                return;
            }
            node = next;
        }
    }
}

// FUNCTION: 0x0041FB90
char *TxnPacket::FUN_0041FB90(char *destination, int unused)
{
    Chunk *chunk = first;
    unsigned offset = 0;
    while (chunk)
    {
        Chunk *next = chunk->next;
        memcpy(destination + offset, chunk + 1, chunk->used);
        offset += chunk->used;
        chunk = next;
    }
    return destination;
}

// FUNCTION: 0x0041FBE0
char *TxnPacket::GetTxnName(char *destination, unsigned size)
{
    unsigned n = GetSize();
    if (!destination || size < n)
        return 0;
    if (!HasChunks())
        return static_cast<char *>(memcpy(destination, data, n));
    return FUN_0041FB90(destination, size);
}

// FUNCTION: 0x0041FC40
const char *TxnPacket::Find(const char *key)
{
    const char *result = 0;
    Chunk *node = first;
    if (!node)
    {
        result = DirtySDK::TagFieldFind(data, key);
        if (result)
            return result;
    }
    else
    {
        do
        {
            Chunk *next = node->next;
            result = DirtySDK::TagFieldFind(node->Data(), key);
            if (result)
                return result;
            node = next;
        } while (node);
    }
    return 0;
}

// FUNCTION: 0x0041FC90
unsigned char TxnPacket::Delete(const char *key)
{
    _ReadWriteBarrier();
    Chunk *node = first;
    return node && node->RemoveFromChain(this, key);
}

// FUNCTION: 0x0041FCE0
bool TxnPacket::HasError() const
{
    return status != 0;
}

// FUNCTION: 0x0041FCF0
void TxnPacket::AppendData(const void *source, unsigned size)
{
    if (!first && chunkCount)
    {
        if (capacity - length < size)
        {
            status = -100;
            return;
        }
        memcpy(data + length, source, size);
        length = strlen(data);
        return;
    }

    unsigned n = 0;
    if (!chunkCount)
    {
        n = GetFragmentationSize();
        if (size > n)
            n = GetFragmentationSize() * (size / n + 1);
        FUN_0041FA90(n);
    }
    if (last->size - last->used < size)
        FUN_0041FA20(FUN_0041F9C0(n, size));
    memcpy(data, source, size);
    length += size - last->used;
    last->used = size;
}

// FUNCTION: 0x0041FDE0
bool TxnPacket::GetString(const char *key, char *out, int size)
{
    const char *value = Find(key);
    if (value)
    {
        DirtySDK::TagFieldGetString(value, out, size, "");
        return true;
    }
    *out = 0;
    return false;
}

// FUNCTION: 0x0041FE20
void TxnPacket::Clear()
{
    if (first)
    {
        Chunk *n = first->next;
        while (n)
        {
            Chunk *nx = n->next;
            if (!DAT_00C1D9E0)
                printf("no FESL allocator defined\n");
            DAT_00C1D9E0->vf08_Free(n, 3);
            n = nx;
        }
        capacity = first->size;
        first->next = 0;
        first->used = 0;
        last = first;
        chunkCount = 1;
        data = first->Data();
    }
    if (data)
        *data = 0;
    length = 0;
    status = 0;
    packetMode = 4;
}

} // namespace Fesl
// FUNCTION: 0x0041FEB0
int __cdecl FUN_0041FEB0(unsigned char *buffer, int size, unsigned char *text)
{
    if (!buffer)
        return -1;
    unsigned char first;
    if (!text || (first = *text) <= 32)
        return -1;
    unsigned char *p = buffer;
    unsigned char *end;
    unsigned char *output;
    if (first == '~')
    {
        if (!*p)
            goto ready;
        do
        {
            ++p;
        } while (*p);
        if (p == buffer || p[-1] < 32 || p[-1] == DAT_00bf1482 || p >= buffer + size - 1)
            goto ready;
        *p++ = DAT_00bf1482;
        *p = 0;
        _ReadWriteBarrier();
        end = p;
        output = p;
        goto found;
    }
    bool matched = false;
    if (!*p)
        goto ready;
    do
    {
        if (*p <= 32)
        {
            ++p;
            continue;
        }
        if (DAT_00ae1108[*p] == 1)
            goto ready;
        _ReadBarrier();
        unsigned char a = DAT_00ae1108[*p];
        unsigned char b = DAT_00ae1108[first];
        if (a == b)
        {
            unsigned char *q = text;
            int offset = p - q;
            do
            {
                if (a < 2)
                    break;
                a = DAT_00ae1108[q[offset + 1]];
                b = DAT_00ae1108[q[1]];
                ++q;
            } while (a == b);
        }
        if ((unsigned)b + (unsigned)a == 2)
        {
            matched = true;
            break;
        }
        do
        {
            ++p;
        } while (*p >= 32);
    } while (*p);
    if (!matched)
    {
        if (p != buffer && p[-1] >= 32 && (unsigned)p[-1] != (int)DAT_00bf1482 && p < buffer + size - 1)
        {
            *p++ = DAT_00bf1482;
            *p = 0;
        }
    ready:
        end = p;
        output = p;
        goto found;
    }
    end = p;
    output = p;
    while (*end >= 32)
        ++end;
    if (*end > 0)
        ++end;
found:
    int count = 0;
    while (text[count] >= 32)
        ++count;
    ++count;
    int delta = count - (end - p);
    p = end;
    while (*p)
        ++p;
    ++p;
    if (delta > 0 && buffer + size - p < delta)
        return -1;
    if (!delta)
    {
        if (!memcmp(output, text, count))
            return 0;
    }
    else
    {
        if (delta > 0)
            memmove(end + delta, end, p - end);
        if (delta < 0)
            memmove(output, output - delta, p - (output - delta));
    }
    memcpy(output, text, count);
    if (!output[count] && DAT_00bf1482 != 10)
    {
        output[count - 1] = 0;
        return count;
    }
    output[count - 1] = (volatile char &)DAT_00bf1482;
    return count;
}

// FUNCTION: 0x00420170
static int FUN_00420170(char *dst, int dstSize, const char *key, const char *val, int valSize)
{
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    char *tmp = (char *)DAT_00C1D9E0->vf07_Allocate(valSize + 0x200, 2);
    if (!val)
    {
        DirtySDK::TagFieldDelete(dst, key);
        return 0;
    }
    char *p = tmp;
    if (!key)
    {
        *dst = '\0';
    }
    else
    {
        for (const char *k = key; *k != 0; ++k)
            *p++ = *k;
        *p++ = '=';
    }
    unsigned int rem = (unsigned int)((tmp - p) + 4);
    const char *s = val;
    while (*s && *s != ' ')
        s++;
    if (*s == ' ')
    {
        *p++ = '"';
        rem--;
    }
    while (*val && rem > 0)
    {
        _ReadBarrier();
        unsigned char c = (unsigned char)*val;
        if (c < 0x20 || c == 0x7f || c == '=' || c == '"' || c == ':' || c == '%' || c == '^')
        {
            if (rem >= 3)
            {
                *p++ = '%';
                *p++ = s_hexHi[(unsigned char)*val];
                *p++ = s_hexLo[(unsigned char)*val];
            }
            rem -= 3;
        }
        else
        {
            *p++ = c;
            rem--;
        }
        val++;
    }
    if (rem <= 0)
        return -1;
    if (*s == ' ')
        *p++ = '"';
    *p = '\0';
    int res = FUN_0041FEB0(reinterpret_cast<unsigned char *>(dst), dstSize, reinterpret_cast<unsigned char *>(tmp));
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    DAT_00C1D9E0->vf08_Free(tmp, 2);
    return res;
}

namespace Fesl
{
// FUNCTION: 0x004202F0
bool TxnPacket::GetBinaryField(const char *key, void *out, int size)
{
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    unsigned n = ((unsigned)(size + 2) / 3) * 4 + 1;
    char *buf = static_cast<char *>(DAT_00C1D9E0->vf07_Allocate(n, 2));
    if (!buf)
    {
        DAT_00C1D9E8->Printf(0, "--- out of memory\n");
        return false;
    }
    const char *field = Find(key);
    if (field)
    {
        DirtySDK::TagFieldGetString(field, buf, n, "");
        if (n & 1)
        {
            DirtySDK::Base64Decode(((size + 2) / 3) * 4, buf, (char *)out);
        }
        else
        {
            DirtySDK::Base64Decode(((size + 2) / 3) * 4, (const char *)buf, (char *)out);
        }
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        DAT_00C1D9E0->vf08_Free(buf, 2);
        return true;
    }
    *buf = 0;
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    DAT_00C1D9E0->vf08_Free(buf, 2);
    return false;
}

// FUNCTION: 0x004208C0
unsigned char FUN_004208C0(FeslAriesPacket *out, TxnPacket *source)
{
    unsigned char allocated = 0;
    out->type = source->messageType;
    out->subtype = source->GetFlags();
    if (source->first && source->first != source->last)
    {
        unsigned length = source->length;
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        unsigned size = length + 1;
        out->payload = static_cast<char *>(DAT_00C1D9E0->vf07_Allocate(size, 2));
        source->GetTxnName(const_cast<char *>(out->payload), length);
        const_cast<char *>(out->payload)[length] = 0;
        out->size = size;
        allocated = 1;
    }
    else
    {
        out->payload = source->data;
        out->size = source->length + 1;
    }
    out->encrypted = source->encrypted;
    out->fields = source->value;
    return allocated;
}

// FUNCTION: 0x00424420
inline __declspec(noinline) TxnPacket::TxnPacket()
{
    data = 0;
    length = 0;
    capacity = 0;
    transactionId = 0;
    status = 0;
    flags = 0;
    messageType = 0;
    packetMode = 4;
    encrypted = false;
    last = 0;
    first = 0;
    chunkCount = 0;
    ownsChunks = false;
}

// FUNCTION: 0x00424460
inline __declspec(noinline) TxnPacket::TxnPacket(char *buffer, int size)
{
    data = buffer;
    capacity = size;
    length = 0;
    transactionId = 0;
    status = 0;
    flags = 0;
    messageType = 0;
    if (buffer)
        *buffer = 0;
    packetMode = 4;
    encrypted = false;
    last = 0;
    first = 0;
    chunkCount = 1;
    ownsChunks = false;
}

// FUNCTION: 0x004244C0
inline __declspec(noinline) TxnPacket::~TxnPacket()
{
    Reset();
}

// FUNCTION: 0x004244D0
int TxnPacket::Reserve(unsigned size, const char *key)
{
    if (!chunkCount)
    {
        unsigned initialSize = GetFragmentationSize();
        if (size > initialSize)
            initialSize *= size / initialSize + 1;
        FUN_0041FA90(initialSize);
    }
    else
    {
        Delete(key);
    }
    return 0;
}

void EmitTxnPacketComdats(char *buffer, int size)
{
    TxnPacket a;
    TxnPacket b(buffer, size);
}

// FUNCTION: 0x00424530
char *TxnPacket::FormatDebugString(char *output, unsigned size)
{
    if (first != 0)
    {
        if (output == 0 || size < length)
            return 0;
        {
            Chunk *chunk = first;
            do
            {
                Chunk *next = chunk->next;
                FUN_00420510(chunk->used, chunk->Data(), output);
                chunk = next;
            } while (chunk != 0);
            return output;
        }
    }
    return 0;
}

// FUNCTION: 0x00424580
void TxnPacket::SetNumber(const char *key, int value)
{
    if (!first && chunkCount)
    {
        int result = DirtySDK::TagFieldSetNumber(data, capacity, key, value);
        if (result < 0)
        {
            status = -100;
            return;
        }
        length = result;
        return;
    }

    Reserve(4, key);
    int result = DirtySDK::TagFieldSetNumber(data, last->size, key, value);
    if (result < 0)
    {
        FUN_0041FA20(GetFragmentationSize());
        result = DirtySDK::TagFieldSetNumber(data, last->size, key, value);
    }
    length += result - last->used;
    last->used = result;
}

// FUNCTION: 0x00424630
__int64 TxnPacket::GetNumber64(const char *key, __int64 fallback)
{
    __int64 result = fallback;
    char storage[64];
    const char *value = Find(key);
    if (value)
    {
        DirtySDK::TagFieldGetString(value, storage, 64, "");
        sscanf(storage, "%I64d", &result);
    }
    return result;
}

// FUNCTION: 0x00424690
void TxnPacket::SetString(const char *key, const char *value)
{
    if (!first && chunkCount)
    {
        int result = DirtySDK::TagFieldSetString(data, capacity, key, value);
        if (result < 0)
            status = -100;
        else
            length = result;
        return;
    }
    if (!key)
    {
        status = 21;
        return;
    }

    unsigned size = value ? strlen(value) : strlen(key) + 32;
    int offset = Reserve(size, key);
    int result = DirtySDK::TagFieldSetString(data, last->size, key, value ? value : "");
    if (result < 0)
    {
        unsigned growth = FUN_0041F9C0(offset, size);
        do
        {
            FUN_0041FA20(growth);
            result = DirtySDK::TagFieldSetString(data, last->size, key, value ? value : "");
            if (result >= 0)
                break;
            FUN_0041FB30();
            growth += GetFragmentationSize();
        } while (true);
    }
    length += result - last->used;
    last->used = result;
}

// FUNCTION: 0x004247C0
void TxnPacket::SetBinary(const char *key, const unsigned char *bytes, int count)
{
    if (!first && chunkCount)
    {
        int result = DirtySDK::TagFieldSetBinary(data, capacity, key, bytes, count);
        if (result < 0)
        {
            status = -100;
            return;
        }
        length = result;
        return;
    }

    unsigned size = strlen(key) + count + 32;
    int offset = Reserve(size, key);
    int result = DirtySDK::TagFieldSetBinary(data, capacity, key, bytes, count);
    if (result < 0)
    {
        unsigned growth = FUN_0041F9C0(offset, size);
        while (result < 0)
        {
            FUN_0041FA20(growth);
            result = DirtySDK::TagFieldSetBinary(data, capacity, key, bytes, count);
            if (result < 0)
            {
                FUN_0041FB30();
                growth += GetFragmentationSize();
            }
        }
    }
    length += result - last->used;
    last->used = result;
}

// FUNCTION: 0x004248C0
void TxnPacket::FUN_004248C0(const char *key, const char *value, int size)
{
    if (!first && chunkCount)
    {
        int written = FUN_00420170(data, capacity, key, value, size);
        if (written < 0)
        {
            status = -100;
            return;
        }
        length = written;
        return;
    }

    unsigned needed = strlen(key) + size + 32;
    int offset = Reserve(needed, key);
    int written = FUN_00420170(data, capacity, key, value, size);
    if (written < 0)
    {
        needed = FUN_0041F9C0(offset, needed);
        while (written < 0)
        {
            FUN_0041FA20(needed);
            written = FUN_00420170(data, capacity, key, value, size);
            if (written < 0)
            {
                FUN_0041FB30();
                needed += GetFragmentationSize();
            }
        }
    }
    length += written;
    last->used += written;
}

// FUNCTION: 0x004249C0
void TxnPacket::SetBinaryField(const char *key, const unsigned char *value, unsigned size)
{
    unsigned encodedSize = ((size + 2) / 3) * 4;
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    unsigned capacity = encodedSize + 1;
    char *encoded = static_cast<char *>(DAT_00C1D9E0->vf07_Allocate(capacity, 2));
    if (!encoded)
    {
        DAT_00C1D9E8->Printf(reinterpret_cast<unsigned>(encoded), "--- out of memory\n");
        return;
    }
    DirtySDK::Base64Encode(size, value, encoded);
    FUN_004248C0(key, encoded, capacity);
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    DAT_00C1D9E0->vf08_Free(encoded, 2);
}

} // namespace Fesl
// Formats a mask as a comma-separated list of bit indices.
// FUNCTION: 0x004277E0
void FUN_004277E0(Fesl::TxnPacket *object, const char *name, unsigned mask)
{
    char buffer[32] = {0};
    char *p = buffer;
    bool first = true;
    for (int i = 0; i < 7; ++i)
    {
        unsigned bit;
        switch (i)
        {
        case 0:
            bit = 1;
            break;
        case 1:
            bit = 2;
            break;
        case 2:
            bit = 4;
            break;
        case 3:
            bit = 8;
            break;
        case 4:
            bit = 16;
            break;
        case 5:
            bit = 32;
            break;
        case 6:
            bit = 64;
            break;
        default:
            bit = 1;
            break;
        }
        if (mask & bit)
        {
            int written;
            if (first)
            {
                first = false;
                written = sprintf(buffer, "%d", i);
            }
            else
            {
                written = sprintf(p, ",%d", i);
            }
            p += written;
        }
    }
    object->SetString(name, buffer);
}

namespace Fesl
{
// FUNCTION: 0x009601A0
int TxnPacket::GetStatus() const
{
    return status;
}

} // namespace Fesl
char DAT_00bf1482 = 10;
