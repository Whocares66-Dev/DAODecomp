#include "OC3Ent/Face/FxCompiledFaceGraph.h"
#include "OC3Ent/Face/FxArrayBaseCopy.h"
#include <string.h>

bool FUN_00A08DE0(OC3Ent::Face::FxString &value, const char *text);

namespace OC3Ent
{
namespace Face
{

// Inserts a string and value into a hash bucket unless it is already present.
// From src/ThirdParty_FaceFX/0x00A16010_FUN_00A16010.cpp
// FUNCTION: 0x00A16010
bool FxCompiledFaceGraphHash::Insert(const char *text, const unsigned int &value)
{
    unsigned hash = 0x1505;
    unsigned len = strlen(text);
    for (unsigned i = 0; i < len; ++i)
        hash = hash * 33 + text[i];
    FxCompiledHashBucket &bucket = buckets[hash & 0x7ff];
    FxCompiledHashEntry *p = bucket.data;
    FxCompiledHashEntry *end = p + bucket.count;
    for (;;)
    {
        if (p == end)
        {
            if (bucket.count)
                ++collisions;
            ++count;
            FxString str(text, 0xffffffff);
            FxCompiledHashEntry e(str, value);
            bucket.PushBack(e);
            return true;
        }
        if (::FUN_00A08DE0(p->key, text))
        {
            ++hits;
            return false;
        }
        ++p;
    }
}

} // namespace Face
} // namespace OC3Ent
