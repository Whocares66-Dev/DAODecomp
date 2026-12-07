#include "PCH/ResourcesPCH.h"
#include "Resource.h"
#include "WStringMap.h"
class ResourceProcessor;
namespace ECBase { class ECString; }

// FUNCTION: 0x004E6F30
ResourceProcessor *Resource::FindProcessor(ECBase::ECString *extension)
{
    return s_processors.GetOrDefault(*extension);
}

struct DeletingResourceProcessorMap : public WStringMap<ResourceProcessor *>
{
    __declspec(noinline) void EraseAndDelete(const ECBase::ECString &key);
};

// FUNCTION: 0x004E6F50
__declspec(noinline) void DeletingResourceProcessorMap::EraseAndDelete(const ECBase::ECString &key)
{
    Map::iterator it;
    it = map.find(key);
    if (it != map.end())
    {
        delete it->second;
        map.erase(it);
    }
}

// FUNCTION: 0x004E6FC0
void Resource::RegisterProcessor(const void *extension, void *processor)
{
    const ECBase::ECString &key = *static_cast<const ECBase::ECString *>(extension);
    if (s_processors.map.find(key) != s_processors.map.end())
    {
        static_cast<DeletingResourceProcessorMap &>(s_processors).EraseAndDelete(key);
    }
    if (processor != 0)
    {
        s_processors.Insert(key, reinterpret_cast<ResourceProcessor *const &>(processor));
    }
}

// FUNCTION: 0x00ACED70 `dynamic initializer for 'Resource::s_processors''
// FUNCTION: 0x00AD5870 `dynamic atexit destructor for 'Resource::s_processors''
WStringMap<ResourceProcessor *> Resource::s_processors(0);
