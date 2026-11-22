#include <map>
#include <vector>
#include "Math/VectorUA4f.h"
#include "Math/Matrix4x4f.h"  // verified class header (tools/adopt.py)

namespace Multithreading {
template<class T>
class SynchSafePointer {
public:
    T* pointer;
    int count;
    void Release();
    ~SynchSafePointer() { Release(); }
};
}

namespace ECBase {
template<class T>
class ECDynArray {
public:
    std::vector<void*> items;
    void Clear(bool release);
};
}

namespace Math {

}

namespace Core {
template<class K, class V>
class Map {
public:
    typedef std::map<K, V> MapType;
    struct Iterator {
        typename MapType::iterator iter;
        bool valid;
    };

    MapType map;
    K defaultKey;
    V defaultValue;

    __forceinline bool Begin(Iterator& it) {
        if (map.size() != 0) {
            it.iter = map.begin();
            it.valid = true;
            return true;
        }
        return false;
    }

    __forceinline bool Next(Iterator& it) {
        if (it.valid) {
            ++it.iter;
            if (it.iter == map.end()) {
                it.valid = false;
                return false;
            }
            return it.valid;
        }
        return false;
    }

    __forceinline V& GetValue(Iterator& it) {
        if (it.valid) {
            return it.iter->second;
        }
        return defaultValue;
    }

    __forceinline void Clear() {
        map.clear();
    }
};
}

namespace Graphics {
struct MaterialTextureDeclaration;

class MaterialObject {
public:
    int pad0[0x78 / 4];
    Core::Map<unsigned int, Multithreading::SynchSafePointer<int> > textureDefaults;
    Core::Map<unsigned int, ECBase::ECDynArray<Math::VectorUA4f> > vector4ArrayDefaults;
    Core::Map<unsigned int, Math::VectorUA4f> vector4Defaults;
    Core::Map<unsigned int, float> floatDefaults;
    Core::Map<unsigned int, unsigned int> soundTypeDefaults;
    Core::Map<unsigned int, Math::Matrix4x4f*> matrixDefaults;
    ECBase::ECDynArray<MaterialTextureDeclaration> declaredTextures;

    void ClearParameters();
};
}

// FUNCTION: 0x00501A50
void Graphics::MaterialObject::ClearParameters()
{
    {
        Core::Map<unsigned int, Math::Matrix4x4f*>::Iterator it;
        if (matrixDefaults.Begin(it)) {
            do {
                delete matrixDefaults.GetValue(it);
            } while (matrixDefaults.Next(it));
        }
    }
    {
        Core::Map<unsigned int, Math::VectorUA4f>::Iterator it;
        if (vector4Defaults.Begin(it)) {
            do {
            } while (vector4Defaults.Next(it));
        }
    }
    {
        Core::Map<unsigned int, float>::Iterator it;
        if (floatDefaults.Begin(it)) {
            do {
            } while (floatDefaults.Next(it));
        }
    }
    textureDefaults.Clear();
    vector4ArrayDefaults.Clear();
    vector4Defaults.Clear();
    floatDefaults.Clear();
    soundTypeDefaults.Clear();
    matrixDefaults.Clear();
    declaredTextures.Clear(false);
}
