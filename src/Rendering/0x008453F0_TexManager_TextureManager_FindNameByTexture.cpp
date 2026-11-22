#include <Graphics/IMemoryFootprint.h>
#include <Multithreading/ScopedLock.h>
#include "std/_Tree/const_iterator.h"  // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace Graphics { class Texture; }
namespace Multithreading { template<class T> class SynchSafePointer { public: T* object; int unk4; bool operator==(const SynchSafePointer&) const; }; }
namespace Core {
template<class K, class V> class Map {
public:
    struct Iterator {
        typename std::map<K, V>::const_iterator it;
        bool valid;
    };
    __forceinline void Begin(Iterator& i) const {
        if (entries.size() == 0) {
            i.valid = false;
        } else {
            i.it = entries.begin();
            i.valid = true;
        }
    }
    __forceinline V const& Value(const Iterator& i) const {
        return i.valid ? i.it->second : defaultValue;
    }
    __forceinline void Next(Iterator& i) const {
        if (i.valid) {
            i.it._Inc();
            if (i.it == entries.end()) i.valid = false;
        }
    }
    __forceinline K const& Key(const Iterator& i) const {
        return i.valid ? i.it->first : defaultKey;
    }
    std::map<K, V> entries;
    K defaultKey;
    V defaultValue;
};
}


template<class T> bool Multithreading::SynchSafePointer<T>::operator==(const SynchSafePointer& other) const { return object==other.object; }
extern std::wstring g_emptyString;
namespace TexManager {
class TextureManager : public Graphics::IMemoryFootprint {
public:
 Core::Map<std::wstring,Multithreading::SynchSafePointer<Graphics::Texture> > map04,map34;
 int pad64[(0xb0-0x64)/4]; Multithreading::Mutex mutexB0;
 const std::wstring& FindNameByTexture(const Multithreading::SynchSafePointer<Graphics::Texture>& texture);
};
}
// FUNCTION: 0x008453F0
const std::wstring& TexManager::TextureManager::FindNameByTexture(const Multithreading::SynchSafePointer<Graphics::Texture>& texture) {
 Multithreading::ScopedLock lock(&mutexB0,true);
 Core::Map<std::wstring,Multithreading::SynchSafePointer<Graphics::Texture> >::Iterator i;
 i.valid=false;
 if(texture.object) {
  for(map04.Begin(i);i.valid;map04.Next(i)) {
   if(map04.Value(i)==texture) return map04.Key(i);
  }
  for(map34.Begin(i);i.valid;map34.Next(i)) {
   if(map34.Value(i)==texture) return map34.Key(i);
  }
 }
 return g_emptyString;
}
