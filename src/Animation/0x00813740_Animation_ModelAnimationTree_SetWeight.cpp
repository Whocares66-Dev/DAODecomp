void __cdecl _invalid_parameter_noinfo();
namespace GraphicsStructures {
class Object;
}

namespace ECBase {
template <class T>
class ECDynArray {
public:
	static T s_default;
	__forceinline unsigned size() const { return first == 0 ? 0 : (unsigned)(last-first); }
	__forceinline T& vec_at(unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return first[i]; }
	__forceinline T& operator[](unsigned i) { if (i < size()) return vec_at(i); return s_default; }
	int unk0;
	T* first;
	T* last;
	int unk1;
};
}

namespace Multithreading {
template <class T>
class SynchSafePointer {
public:
	SynchSafePointer(void* object);
	~SynchSafePointer();
	int pad0[2];
};
}

namespace Animation {
class WeightTween {
public:
	WeightTween();
	~WeightTween();
	void SetImmediate(float value);
	void SetLinear(float target, float blend);
	int pad0[1];
};

class IModelAnimationTree {
public:
};

class ModelAnimationTree : public Animation::IModelAnimationTree {
public:
	class Entry {
	public:
		int pad0[2];
		WeightTween tween;
		float weight;
		int unk10;
		int unk14;
		int unk18;
		int unk1C;
		float rate;
		float unk24;
		int unk28;
		unsigned short clipId;
		unsigned short playhead;
		unsigned short unk30;
		bool alive;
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
	virtual int GetTreeName();
	virtual bool PlayNode(void* node, float speed, float startTime);
	virtual bool StopNode(void* name);
	virtual bool SetSpeed(void* name, float speed);
	virtual bool Seek(void* name, float seconds, bool fireEvents);
	virtual float GetTime(void* name);
	virtual float GetClipLength(void* node);
	virtual bool IsAdditive(void* node, unsigned char* out);
	virtual bool IsOverride(void* node, unsigned char* out);
	virtual bool IsLooping(void* name, bool* looping);
	virtual bool HasNode(const void* nameKey);
	virtual void CountClips();
	virtual void* GetClipNames(void* out);
	virtual void GetNodesWithClips();
	virtual void GetNodeNames();
	virtual bool BindClip(void* clipHandle, void* nodes, void* out);
	virtual void ClearClipIds();
	virtual int FindNode(const void* nameKey);

	GraphicsStructures::Object* model;
	int pad0[2];
	ECBase::ECDynArray<Entry> entries;
};
}

using namespace Animation;

// FUNCTION: 0x00813740
bool ModelAnimationTree::SetWeight(void* node, float target, float blend)
{
    int idx = FindNode(node);
    WeightTween* tw = 0;
    if (idx != -1) {
        Entry* e = &entries[idx];
        if (e) tw = &e->tween;
    }
    if (!tw) return false;
    if (blend == -1.0f) tw->SetImmediate(target);
    else tw->SetLinear(target, blend);
    return true;
}
