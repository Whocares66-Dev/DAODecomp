#include "PCH/ResourcesPCH.h"
#include "Resource.h"
#include "WStringMap.h"

// FUNCTION: 0x004E6E50 std::_Tree<std::_Tmap_traits<ECBase::ECString, EC::PureResourceHelper *> >::const_iterator::_Dec

// FUNCTION: 0x004E6F30
EC::PureResourceHelper *Resource::FindProcessor(const ECBase::ECString &extension)
{
    return s_processors.GetOrDefault(extension);
}

// FUNCTION: 0x004E6F50 WStringMap<EC::PureResourceHelper *>::EraseAndDelete

// FUNCTION: 0x004E6FC0
void Resource::RegisterProcessor(const ECBase::ECString *extension, EC::PureResourceHelper *processor)
{
    const ECBase::ECString &key = *extension;
    if (s_processors.map.find(key) != s_processors.map.end())
    {
        s_processors.EraseAndDelete(key);
    }
    if (processor != 0)
    {
        s_processors.Insert(key, processor);
    }
}

// FUNCTION: 0x00ACED70 `dynamic initializer for 'Resource::s_processors''
// FUNCTION: 0x00AD5870 `dynamic atexit destructor for 'Resource::s_processors''
WStringMap<EC::PureResourceHelper *> Resource::s_processors(0);
