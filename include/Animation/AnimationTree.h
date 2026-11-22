#pragma once
#define vector vcvector
#define wstring vcwstring
#include <hash_map>
#undef vector
#undef wstring
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
extern "C" void __cdecl _invalid_parameter_noinfo();
extern int DAT_00c313c4;
namespace std {
template<class T> class vector { public:
 explicit vector(unsigned int count);
 void _Tidy() throw();
 ~vector() { _Tidy(); }
 void VectorReserveIfLarger(unsigned int); void push_back(const T&); void resize(unsigned int);
 unsigned int size() const { return _Myfirst == 0 ? 0 : _Mylast - _Myfirst; }
 __forceinline T& operator[](unsigned int i) { T* p; if (i < size()) { if (i >= size()) _invalid_parameter_noinfo(); p = &_Myfirst[i]; _ReadWriteBarrier(); } else { p = (T*)&DAT_00c313c4; } return *p; }
 int unk0; T* _Myfirst; T* _Mylast; T* _Myend;
};
}
namespace Multithreading {
class SynchSafePointerListBase { public: SynchSafePointerListBase(); virtual ~SynchSafePointerListBase(); virtual bool IsUnreferenced(); char pad0[0x10]; unsigned int strongCount; char padTail[32]; };
template<class T> class SynchSafePointerList : public virtual SynchSafePointerListBase { public: SynchSafePointerList(); virtual ~SynchSafePointerList(); };
}
class Resources { public: Resources(); void Release(); ~Resources() { Release(); } Resources& operator=(const Resources&); int Size(); int unk0; };
class ResourceHandle { public: ResourceHandle(); ~ResourceHandle(); ResourceHandle& operator=(const ResourceHandle&); void operator=(int*); int unk0, unk4; };
struct Node { int pad[5]; unsigned int count; int pad2; };
namespace Animation {
struct HashMap { stdext::hash_map<unsigned int, int> map; int unk28; int unk2C; HashMap() : unk28(0), unk2C(0) {} };
#pragma vtordisp(off)
class AnimationTree : public Multithreading::SynchSafePointerList<AnimationTree> {
public:
 AnimationTree(void*, const Resources&); AnimationTree(void*, void*);
 virtual void* CreateInstance(); virtual void GetMemoryFootprint(unsigned int*, unsigned int*); virtual ~AnimationTree();
 void* GetNodeName(unsigned int); void* GetNodeClipName(unsigned int); bool GetClipNames(std::vector<unsigned int>*); unsigned char GetNodesWithClips(std::vector<unsigned int>&); bool GetNodeNames(std::vector<void*>*); void Load(void*);
 Resources unk8; void* unkC; int unk10, unk14; Node* unk18; unsigned int unk1C; ResourceHandle* unk20; HashMap map24;
};
}


