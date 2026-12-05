// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/HandlerMap.h"
#include <EASTL/algorithm.h>
#include <math.h>
#include "Fesl/FeslUnknown_00425940.h"
#include "Fesl/AllocatorImpl.h"
#include "Fesl/FeslAlloc.h"
#include <EASTL/string.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// FUNCTION: 0x00421420
void Fesl::HandlerMap::FUN_00421420(FeslHandlerNode **table, unsigned count)
{
    for (unsigned i = 0; i < count; ++i)
    {
        FeslHandlerNode *node = table[i];
        while (node)
        {
            FeslHandlerNode *current = node;
            node = node->next;
            if (!DAT_00C1D9E0)
                printf("no FESL allocator defined\n");
            if (DAT_00C1D9E0)
                DAT_00C1D9E0->vf08_Free(current, 0);
            else
                free(current);
        }
        table[i] = 0;
    }
}

void *__stdcall FUN_004214A0(unsigned);

// FUNCTION: 0x00421550
void *Fesl::CharBuffer::Allocate(size_t size)
{
    if (DAT_00C1D9E0 == 0)
        printf("no FESL allocator defined\n");
    if (DAT_00C1D9E0 != 0)
        return DAT_00C1D9E0->vf07_Allocate(size, 0);
    return malloc(size);
}

// FUNCTION: 0x00425940
void Fesl::CharBuffer::FUN_00425940()
{
    char *p = first;
    if (end - p > 1 && p)
    {
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        if (DAT_00C1D9E0)
            DAT_00C1D9E0->vf08_Free(p, 0);
        else
            free(p);
    }
}

static __forceinline const size_t &MaxCapacity(const size_t &first, const size_t &second)
{
    return first < second ? second : first;
}

static __forceinline char *CopyRange(const char *first, const char *last, char *out)
{
    memmove(out, first, last - first);
    return out + (last - first);
}

// FUNCTION: 0x00425990
Fesl::FeslHandlerNode *Fesl::HandlerMap::FUN_00425990(const InsertValue &value)
{
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    FeslHandlerNode *node =
        DAT_00C1D9E0 ? static_cast<FeslHandlerNode *>(DAT_00C1D9E0->vf07_Allocate(sizeof(FeslHandlerNode), 0))
                     : static_cast<FeslHandlerNode *>(malloc(sizeof(FeslHandlerNode)));
    if (node)
    {
        node->key = value.key;
        node->value = value.handler;
    }
    node->next = 0;
    return node;
}

// FUNCTION: 0x004259F0
void Fesl::HandlerMap::FUN_004259F0(unsigned size)
{
    FeslHandlerNode **newBuckets = static_cast<FeslHandlerNode **>(FUN_004214A0(size));
    for (unsigned i = 0; i < bucketCount; ++i)
    {
        while (FeslHandlerNode *node = buckets[i])
        {
            unsigned index = node->key % size;
            buckets[i] = node->next;
            node->next = newBuckets[index];
            newBuckets[index] = node;
        }
    }
    FeslHandlerNode **old = buckets;
    if (bucketCount > 1)
    {
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        if (DAT_00C1D9E0)
            DAT_00C1D9E0->vf08_Free(old, 0);
        else
            free(old);
    }
    bucketCount = size;
    buckets = newBuckets;
}

// FUNCTION: 0x00425AB0
Fesl::CharBuffer *Fesl::CharBuffer::Append(const char *begin, const char *finish)
{
    if (begin != finish)
    {
        size_t count = finish - begin;
        size_t length = last - first;
        size_t capacity = end - first - 1;
        if (length + count > capacity)
        {
            size_t needed = length + count;
            size_t grown = capacity > 8 ? capacity * 2 : 8;
            size_t size = MaxCapacity(grown, needed) + 1;
            char *buffer = static_cast<char *>(Allocate(size));
            char *newEnd = CopyRange(first, last, buffer);
            newEnd = CopyRange(begin, finish, newEnd);
            *newEnd = 0;
            FUN_00425940();
            first = buffer;
            end = buffer + size;
            last = newEnd;
        }
        else
        {
            CopyRange(begin + 1, finish, last + 1);
            last[count] = 0;
            *last = *begin;
            last += count;
        }
    }
    return this;
}

__forceinline void Fesl::CharBuffer::Erase(char *dest, char *begin, char *finish)
{
    if (dest != begin)
    {
        memmove(dest, begin, finish - begin + 1);
        last += dest - begin;
    }
}

// FUNCTION: 0x0042A150
void Fesl::HandlerMap::FUN_0042A150()
{
    FUN_00421420(buckets, bucketCount);
    FeslHandlerNode **buffer = buckets;
    count = 0;
    if (bucketCount > 1)
    {
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        if (DAT_00C1D9E0)
            DAT_00C1D9E0->vf08_Free(buffer, 0);
        else
            free(buffer);
    }
}

// Scalar deleting destructor emitted for the callback dispatcher.

// FUNCTION: 0x0042A1B0
Fesl::HandlerMap::Iterator Fesl::HandlerMap::Find(const unsigned &key)
{
    unsigned k = key;
    unsigned count = bucketCount;
    FeslHandlerNode **array = buckets;
    FeslHandlerNode **slot = &array[k % count];
    FeslHandlerNode *entry = *slot;
    while (entry)
    {
        if (k == entry->key)
            break;
        entry = entry->next;
    }
    return entry ? Iterator(entry, slot) : Iterator(array[count], &array[count]);
}

// FUNCTION: 0x0042A210
unsigned int *LowerBoundU32(unsigned int *first, unsigned int *last, const unsigned int &val)
{
    int count = last - first;
    while (count > 0)
    {
        int half = count >> 1;
        unsigned int *mid = first + half;
        if (*mid < val)
        {
            first = mid + 1;
            count = count - half - 1;
        }
        else
        {
            count = half;
        }
    }
    return first;
}

unsigned int DAT_00AE12A0[257] = {
    2u,          3u,          5u,          7u,          11u,         13u,         17u,         19u,         23u,
    29u,         31u,         37u,         41u,         43u,         47u,         53u,         59u,         61u,
    67u,         71u,         73u,         79u,         83u,         89u,         97u,         103u,        109u,
    113u,        127u,        137u,        139u,        149u,        157u,        167u,        179u,        193u,
    199u,        211u,        227u,        241u,        257u,        277u,        293u,        313u,        337u,
    359u,        383u,        409u,        439u,        467u,        503u,        541u,        577u,        619u,
    661u,        709u,        761u,        823u,        887u,        953u,        1031u,       1109u,       1193u,
    1289u,       1381u,       1493u,       1613u,       1741u,       1879u,       2029u,       2179u,       2357u,
    2549u,       2753u,       2971u,       3209u,       3469u,       3739u,       4027u,       4349u,       4703u,
    5087u,       5503u,       5953u,       6427u,       6949u,       7517u,       8123u,       8783u,       9497u,
    10273u,      11113u,      12011u,      12983u,      14033u,      15173u,      16411u,      17749u,      19183u,
    20753u,      22447u,      24281u,      26267u,      28411u,      30727u,      33223u,      35933u,      38873u,
    42043u,      45481u,      49201u,      53201u,      57557u,      62233u,      67307u,      72817u,      78779u,
    85229u,      92203u,      99733u,      107897u,     116731u,     126271u,     136607u,     147793u,     159871u,
    172933u,     187091u,     202409u,     218971u,     236897u,     256279u,     277261u,     299951u,     324503u,
    351061u,     379787u,     410857u,     444487u,     480881u,     520241u,     562841u,     608903u,     658753u,
    712697u,     771049u,     834181u,     902483u,     976369u,     1056323u,    1142821u,    1236397u,    1337629u,
    1447153u,    1565659u,    1693859u,    1832561u,    1982627u,    2144977u,    2320627u,    2510653u,    2716249u,
    2938679u,    3179303u,    3439651u,    3721303u,    4026031u,    4355707u,    4712381u,    5098259u,    5515729u,
    5967347u,    6456007u,    6984629u,    7556579u,    8175383u,    8844859u,    9569143u,    10352717u,   11200489u,
    12117689u,   13109983u,   14183539u,   15345007u,   16601593u,   17961079u,   19431899u,   21023161u,   22744717u,
    24607243u,   26622317u,   28802401u,   31160981u,   33712729u,   36473443u,   39460231u,   42691603u,   46187573u,
    49969847u,   54061849u,   58488943u,   63278561u,   68460391u,   74066549u,   80131819u,   86693767u,   93793069u,
    101473717u,  109783337u,  118773397u,  128499677u,  139022417u,  150406843u,  162723577u,  176048909u,  190465427u,
    206062531u,  222936881u,  241193053u,  260944219u,  282312799u,  305431229u,  330442829u,  357502601u,  386778277u,
    418451333u,  452718089u,  489790921u,  529899637u,  573292817u,  620239453u,  671030513u,  725980837u,  785430967u,
    849749479u,  919334987u,  994618837u,  1076067617u, 1164186217u, 1259520799u, 1362662261u, 1474249943u, 1594975441u,
    1725587117u, 1866894511u, 2019773507u, 2185171673u, 2364114217u, 2557710269u, 2767159799u, 2993761039u, 3238918481u,
    3504151727u, 3791104843u, 4101556399u, 4294967291u, 4294967291u,
};

struct FeslPoolNode
{
    FeslPoolNode *left;
    FeslPoolNode *right;
};
class FeslNodePool
{
  public:
    char pad0[0x18];
    FeslPoolNode *unk18;
    char pad1c[4];
    FeslPoolNode *unk20;
    FeslPoolNode *unk24;
    void FUN_0042E5A0(FeslPoolNode *node);
};

// FUNCTION: 0x0042A250 eastl::basic_string<char,eastl::allocator>::assign
template <> eastl::string &eastl::string::assign(const char *begin, const char *finish)
{
    unsigned count = finish - begin;
    if (count <= static_cast<unsigned>(mpEnd - mpBegin))
    {
        memmove(mpBegin, begin, count);
        char *oldEnd = mpEnd;
        char *dest = mpBegin + count;
        if (dest != oldEnd)
        {
            memmove(dest, oldEnd, mpEnd - oldEnd + 1);
            mpEnd += dest - oldEnd;
        }
    }
    else
    {
        memmove(mpBegin, begin, mpEnd - mpBegin);
        reinterpret_cast<Fesl::CharBuffer *>(this)->Append(begin + (mpEnd - mpBegin), finish);
    }
    return *this;
}

// FUNCTION: 0x0042E400
void Fesl::HandlerMap::GrowthPolicy::CalculateBucketCount(Result *result, unsigned int count, unsigned int a,
                                                          unsigned int b)
{
    float *self = reinterpret_cast<float *>(this);
    Result *__restrict out = result;
    const unsigned int total = b + a;
    if (total > *(unsigned int *)(self + 2))
    {
        if (count == 1)
            count = 0;

        float needed = (float)total / self[0];

        if (needed > (float)count)
        {
            needed = eastl::max_alt<float>(needed, (float)count * self[1]);
            unsigned int selected = *LowerBoundU32(DAT_00AE12A0, DAT_00AE12A0 + 256, (unsigned int)needed);
            *(unsigned int *)(self + 2) = (unsigned int)(float)ceil((float)selected * self[0]);
            out->count = selected;
            out->changed = true;
            return;
        }

        *(unsigned int *)(self + 2) = (unsigned int)(float)ceil((float)count * self[0]);
    }
    out->count = 0;
    out->changed = false;
}

// FUNCTION: 0x0042E5A0
void FeslNodePool::FUN_0042E5A0(FeslPoolNode *node)
{
    while (node)
    {
        FUN_0042E5A0(node->left);
        FeslPoolNode *next = node->right;
        if (node >= unk20 && node < unk24)
        {
            node->left = unk18;
            unk18 = node;
        }
        else
        {
            if (!DAT_00C1D9E0)
                printf("no FESL allocator defined\n");
            if (DAT_00C1D9E0)
                DAT_00C1D9E0->vf08_Free(node, 0);
            else
                free(node);
        }
        node = next;
    }
}

// FUNCTION: 0x0042E620
Fesl::HandlerMap::InsertResult Fesl::HandlerMap::Insert(const InsertValue &value, InsertHint insertHint)
{
    unsigned key = value.key;
    unsigned bucket = key % bucketCount;
    FeslHandlerNode **slot = &buckets[bucket];
    FeslHandlerNode *node = *slot;
    while (node)
    {
        if (key == node->key)
            return InsertResult(node, slot, false);
        node = node->next;
    }
    GrowthPolicy::Result resize;
    growth.CalculateBucketCount(&resize, bucketCount, count, 1);
    node = FUN_00425990(value);
    if (resize.changed)
    {
        bucket = key % resize.count;
        FUN_004259F0(resize.count);
    }
    node->next = buckets[bucket];
    buckets[bucket] = node;
    ++count;
    return InsertResult(node, &buckets[bucket], true);
}
