#include "PCH/ResourcesPCH.h"
#include "Resource.h"
#include "WStringMap.h"
namespace EC { class PureResourceHelper; }
namespace ECBase { class ECString; }

// FUNCTION: 0x004E6F30
EC::PureResourceHelper *Resource::FindProcessor(ECBase::ECString *extension)
{
    return s_processors.GetOrDefault(*extension);
}

struct DeletingResourceProcessorMap : public WStringMap<EC::PureResourceHelper *>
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
void Resource::RegisterProcessor(const ECBase::ECString *extension, EC::PureResourceHelper *processor)
{
    const ECBase::ECString &key = *extension;
    if (s_processors.map.find(key) != s_processors.map.end())
    {
        static_cast<DeletingResourceProcessorMap &>(s_processors).EraseAndDelete(key);
    }
    if (processor != 0)
    {
        s_processors.Insert(key, processor);
    }
}

// FUNCTION: 0x00ACED70 `dynamic initializer for 'Resource::s_processors''
// FUNCTION: 0x00AD5870 `dynamic atexit destructor for 'Resource::s_processors''
WStringMap<EC::PureResourceHelper *> Resource::s_processors(0);
