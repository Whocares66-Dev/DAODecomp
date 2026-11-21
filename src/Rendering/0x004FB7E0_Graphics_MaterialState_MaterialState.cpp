namespace Graphics { struct MaterialSamplerState; class MaterialState; }
namespace Core { struct Core { template<class T> void VectorClear(bool); }; }
namespace std {
template<class A, class B> struct pair { A first; B second; };
template<class T> struct vector { int pad[4]; void _Tidy() throw(); void Clear(bool); ~vector() { _Tidy(); } };
template<> struct vector<Graphics::MaterialSamplerState> { int pad[4]; void _Tidy(); void Clear(bool); ~vector() { _Tidy(); } };
struct wstring { int pad[7]; ~wstring(); };
}
namespace Multithreading {
class SynchSafePointerListBase { public: virtual ~SynchSafePointerListBase(); virtual bool IsUnreferenced(); int pad[9]; };
template<class T> class SynchSafePointerList : public virtual SynchSafePointerListBase { public: ~SynchSafePointerList(); };
template<class T> struct SynchSafePointer { int pad[2]; void Release(); ~SynchSafePointer() { Release(); } };
}
namespace General { struct SafePointer { int pad[2]; ~SafePointer(); }; }
namespace Graphics {
class IMemoryFootprint { public: virtual ~IMemoryFootprint() {} virtual void GetMemoryFootprint(int*, int*) = 0; };
class MaterialState : public Multithreading::SynchSafePointerList<MaterialState>, public IMemoryFootprint {
public:
 virtual ~MaterialState(); virtual void GetMemoryFootprint(int*, int*);
 std::wstring name; bool flag24; char pad24[3]; std::vector<void*> deviceStates; std::vector<MaterialSamplerState> samplerStates; char pad48[12]; Multithreading::SynchSafePointer<int> ssp54; General::SafePointer sp5c;
};
}
// FUNCTION: 0x004FB7E0
Graphics::MaterialState::~MaterialState() {
 reinterpret_cast<Core::Core*>(&deviceStates)->VectorClear<std::pair<int,int> >(false);
 samplerStates.Clear(false);
}


