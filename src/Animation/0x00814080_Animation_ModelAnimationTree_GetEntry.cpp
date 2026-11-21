#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
void __cdecl _invalid_parameter_noinfo();
namespace Stub {
class NodeHolder {
public:
	void* GetDword_0x0();
};
}

namespace ECBase {
template <class T>
class ECDynArray {
public:
	int unk0; T* first; T* last; int unkC;
 static T s_default;
 __forceinline unsigned size() const { return first == 0 ? 0 : (unsigned)(last - first); }
 __forceinline T& vec_at(unsigned i) {
     if (!(i < size())) _invalid_parameter_noinfo();
     return first[i];
 }
 __forceinline T& operator[](unsigned i) {
     if (i < size()) return vec_at(i);
     return s_default;
 }
};
}

namespace Animation {
class IModelAnimationTree {
public:
	virtual ~IModelAnimationTree() {}
};

class ModelAnimationTree : public Animation::IModelAnimationTree {
public:
	class Entry {
	public:
		int pad0[13];
	};
	virtual ~ModelAnimationTree();
	virtual void GetMemoryFootprint(unsigned int* bytes, unsigned int* other);
	virtual void* GetTreeHandle(void* out);
	virtual void* GetEntry(void* name);
	virtual bool SetWeight(void* node, float target, float blend);
	virtual bool SetWeightEased(void* name, float target, float blend);
	virtual bool SetWeightCurve(void* node, void* curve, bool fadeIn);
	virtual float GetWeightByName(const void* name);
	virtual bool SetNotifyTime(void* name, float seconds);
	virtual void Advance(double dt, bool fireEvents);
	virtual void UpdateWeights();
	virtual void GetTreeName();
	virtual bool PlayNode(void* node, float speed, float startTime);
	virtual bool StopNode(void* name);
	virtual bool SetSpeed(void* name, float speed);
	virtual bool Seek(void* name, float seconds, bool fireEvents);
	virtual float GetTime(void* name);
	virtual float GetClipLength(void* node);
	virtual bool IsAdditive(void* node, unsigned char* out);
	virtual bool IsOverride(void* node, unsigned char* out);
	virtual bool IsLooping(void* name, bool* looping);
	virtual void HasNode();
	virtual void CountClips();
	virtual void* GetClipNames(void* out);
	virtual void GetNodesWithClips();
	virtual void GetNodeNames();
	virtual bool BindClip(void* clipHandle, void* nodes, void* out);
	virtual void ClearClipIds();
	virtual int FindNode(const void* nameKey);
	virtual float GetWeight(int index);
	virtual bool IsActive(int index);
	virtual void DumpDebug(void* outLines);
	int pad0[3];
	ECBase::ECDynArray<Entry> entries;
};
}

using namespace Animation;

// FUNCTION: 0x00814080
void* ModelAnimationTree::GetEntry(void* name)
{
	int idx = FindNode(name);
	if (idx != -1) return &entries[(unsigned)idx];
	return 0;
}

