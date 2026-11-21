#include <windows.h>
extern "C" void __cdecl _invalid_parameter_noinfo();
extern void* DAT_00c3185c;
namespace Math { struct Vector4f { float x,y,z,w; }; }
namespace std {
template<class T> struct vector {
    int proxy; T* first; T* last; T* end;
    void _Tidy() throw();
    unsigned size() const { return first == 0 ? 0 : unsigned(last-first); }
    T& operator[](unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
    ~vector() { _Tidy(); }
};
}
namespace ECBase {
template<class T> struct ECDynArray : std::vector<T> {
    void Clear(bool);
    T& operator[](unsigned i) {
        if (i < this->size()) return std::vector<T>::operator[](i);
        return *(T*)&DAT_00c3185c;
    }
};
}
namespace Multithreading {
template<class T> struct SynchSafePointer {
    T* target; unsigned char weak;
    void Release();
    ~SynchSafePointer() { Release(); }
};
}
class CSpeedWind { public: int unk0; ~CSpeedWind(); };
namespace GraphicsStructures {
class SpeedTreeModel { public: virtual ~SpeedTreeModel(); };
class SpeedTreeLibrary {
public:
    virtual ~SpeedTreeLibrary();
    CSpeedWind winds[5]; CSpeedWind extraWind; int unk1C;
    std::vector<Math::Vector4f> windMatrices[5];
    std::vector<float> rockAngles[5];
    std::vector<float> rustleAngles[5];
    std::vector<Math::Vector4f> leafAngles[5];
    int pad160[(0x1c4-0x160)/4];
    ECBase::ECDynArray<float> windPhases;
    Multithreading::SynchSafePointer<int> branchMesh, frondMesh, leafCardMesh, leafMeshMesh;
    ECBase::ECDynArray<SpeedTreeModel*> models;
    std::vector<void*> unk204;
    unsigned flags;
};
}
// FUNCTION: 0x005352A0
GraphicsStructures::SpeedTreeLibrary::~SpeedTreeLibrary() {
    unsigned count = models.size();
    for (unsigned i=0; i<count; ++i) {
        SpeedTreeModel* p = models[i];
        if (p) ::delete p;
    }
    models.Clear(false);
}
