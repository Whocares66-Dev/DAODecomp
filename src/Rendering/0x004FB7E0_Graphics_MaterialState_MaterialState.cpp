// the old SynchSafePointerList stand-ins until this unit's target-class views leave fake std (dev/2026-11-24-cluster-SP.md)
#define DAO_SSPL_LEGACY
#include "Multithreading/SynchSafePointerList.h"  // verified class header (tools/adopt.py)
#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)
namespace Graphics { struct MaterialSamplerState; class MaterialState; }
struct MaterialStateVectorOperations { template<class T> void VectorClear(bool); };
namespace std {
template<class A, class B> struct pair { A first; B second; };

template<> struct vector<Graphics::MaterialSamplerState> { int pad[4]; void _Tidy(); void Clear(bool); ~vector() { _Tidy(); } };
struct wstring { int pad[7]; ~wstring(); };
}
namespace std {
template<> struct vector<pair<int,int> > { int pad[4]; void _Tidy() throw(); ~vector() { _Tidy(); } };
}
namespace MaterialStateStorage {
struct SafePointer : General::SafePointer { int pad[2]; ~SafePointer(); };
struct SynchSafePointer : Multithreading::SynchSafePointer<int> { int pad[2]; void Release(); ~SynchSafePointer() { Release(); } };
}
namespace Graphics {
class MaterialState : public Multithreading::SynchSafePointerList<MaterialState>, public IMemoryFootprint {
public:
 virtual ~MaterialState(); virtual void GetMemoryFootprint(int*, int*);
 std::wstring name; bool flag24; char pad24[3]; std::vector<std::pair<int,int> > deviceStates; std::vector<MaterialSamplerState> samplerStates; char pad48[12]; MaterialStateStorage::SynchSafePointer ssp54; MaterialStateStorage::SafePointer sp5c;
};
}
// FUNCTION: 0x004FB7E0
Graphics::MaterialState::~MaterialState() {
 reinterpret_cast<MaterialStateVectorOperations*>(&deviceStates)->VectorClear<std::pair<int,int> >(false);
 samplerStates.Clear(false);
}


