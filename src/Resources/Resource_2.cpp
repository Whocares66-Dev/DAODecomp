#include "Resource.h"
#include "ECBase/ECString.h"
#include "ECResMan/ResourceSource.h"

// FUNCTION: 0x004CC430 Resource::Resource
template void std::_Construct<Resource, Resource>(Resource *, const Resource &);

// From src/Resources/0x004CEB90_Resource_SetName.cpp
// FUNCTION: 0x004CEB90
void Resource::SetName(ECBase::ECString *n)
{
    name = n->ToLowerAscii();
}

// From src/Resources/0x004E6550_Resource_ReplaceBufferIfValid.cpp
// FUNCTION: 0x004E6550
bool ECResMan::ResourceSource::ReplaceBufferIfValid(Resource *resource, unsigned int a, unsigned int b, unsigned int c)
{
    if (resource != 0)
    {
        return resource->ReplaceBuffer(a, b, (void *)c);
    }
    return false;
}

#include "WStringMap.h"

// FUNCTION: 0x004E6F30
void *Resource::FindProcessor(void *extension)
{
    return s_processors.GetOrDefault(*static_cast<const ECBase::ECString *>(extension));
}

// FUNCTION: 0x004E6FC0
void Resource::RegisterProcessor(const void *extension, void *processor)
{
    const ECBase::ECString &key = *static_cast<const ECBase::ECString *>(extension);
    if (s_processors.map.find(key) != s_processors.map.end())
    {
        s_processors.map.erase(key);
    }
    if (processor != 0)
    {
        s_processors.Insert(key, reinterpret_cast<ResourceProcessor *const &>(processor));
    }
}

WStringMap<ResourceProcessor *> Resource::s_processors(0);
