// FLAGS: /O2 /Ob2 /Oy /GS /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/AchievementManagerImpl.h"
#include "Fesl/AllocatorImpl.h"
#include "Fesl/FeslUnknown_00436F30.h"
#include "Fesl/FeslUnknown_0043C330.h"
#include <EASTL/memory.h>
#include <EASTL/string.h>
#include <EASTL/vector.h>
#include <new>
#include <string.h>

typedef eastl::vector<eastl::string> StringVector;
typedef eastl::vector_map<eastl::string, Fesl::AchievementDefinitionEntry>::base_type Definitions;
typedef Definitions::value_type Def;
typedef eastl::generic_iterator<Def *, void> DefIterator;

template <> void StringVector::DoInsertValue(StringVector::iterator, const StringVector::value_type &);
template <> void StringVector::DoDestroyValues(StringVector::pointer, StringVector::pointer);

struct InlineString : eastl::string
{
    __forceinline explicit InlineString(const char *src) : eastl::string(src)
    {
    }
    __forceinline const char *Begin() const
    {
        return mpBegin;
    }
    __forceinline const char *End() const
    {
        return mpEnd;
    }
    __forceinline const eastl::allocator &Alloc() const
    {
        return mAllocator;
    }
};

struct InlineStringCopy
{
    char *mpBegin;
    char *mpEnd;
    char *mpCapacity;
    eastl::allocator mAllocator;

    __forceinline explicit InlineStringCopy(const InlineString &other)
        : mpBegin(0), mpEnd(0), mpCapacity(0), mAllocator(other.Alloc())
    {
        const char *copyEnd = other.End();
        const char *copyBegin = other.Begin();
        size_t len = static_cast<size_t>(copyEnd - copyBegin) + 1;
        if (len > 1)
        {
            mpBegin = static_cast<char *>(mAllocator.allocate(len, 0));
            mpEnd = mpBegin;
            mpCapacity = mpBegin + len;
        }
        else
        {
            mpBegin = reinterpret_cast<char *>(&eastl::gEmptyString);
            mpEnd = reinterpret_cast<char *>(&eastl::gEmptyString);
            mpCapacity = reinterpret_cast<char *>(&eastl::gEmptyString) + 1;
        }
        char *dst = mpBegin;
        memmove(dst, copyBegin, static_cast<size_t>(copyEnd - copyBegin));
        mpEnd = dst + (copyEnd - copyBegin);
        *mpEnd = 0;
    }
};

struct InlineStringVector : StringVector
{
    __forceinline void PushInline(const InlineString &s)
    {
        if (mpEnd < mpCapacity)
        {
            eastl::string *p = mpEnd++;
            new (p) InlineStringCopy(s);
        }
        else
        {
            DoInsertValue(mpEnd, s);
        }
    }
};

struct AchievementGroupQuery : Fesl::AchievementManagerImpl
{
    void CollectOfflineGroupNames(int **out, int *count);
};

// From src/ThirdParty_Fesl/0x0043C480_FUN_0043C480.cpp
// FUNCTION: 0x0043C480
void AchievementGroupQuery::CollectOfflineGroupNames(int **out, int *count)
{
    InlineStringVector v;
    for (Fesl::GroupMap::iterator g = groups.begin(); g != groups.end(); ++g)
    {
        for (eastl::vector_map<eastl::string, Fesl::AchievementDefinitionEntry>::iterator i = g->second.entries.begin();
             i != g->second.entries.end(); ++i)
        {
            if (i->second.count > 0 && i->second.binary)
            {
                InlineString s(i->second.key);
                v.PushInline(s);
            }
        }
    }
    int nTotal = v.size();
    *count = nTotal;
    if (nTotal)
    {
        Fesl::AllocatorImpl *alloc = Fesl::Allocator::GetInstance();
        unsigned num = v.size();
        int *result = (int *)alloc->vf07_Allocate(num * sizeof(int), 2);
        StringVector::iterator e = v.begin();
        FUN_0043B390();
        int idx = 0;
        for (; e != v.end(); ++e, ++idx)
        {
            const char *name = e->c_str();
            result[idx] = reinterpret_cast<int>(granted.Find(name)->GetName());
        }
        *out = result;
    }
}

// From src/ThirdParty_Fesl/0x0043CB70_FUN_0043CB70.cpp
// FUNCTION: 0x0043CB70 eastl::uninitialized_copy_impl
template DefIterator eastl::uninitialized_copy_impl(DefIterator, DefIterator, DefIterator, eastl::false_type);
