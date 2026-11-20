namespace ECBase {
template <class T>
class ECDynArray {
public:
	unsigned size() const {
		return first == 0 ? 0 : (unsigned)(last - first);
	}
	int pad0;
	T* first;
	T* last;
	int pad1;
	static T s_default;
};
}

namespace Animation {
class IModelAnimationTree {
public:
};

class ModelAnimationTree : public Animation::IModelAnimationTree {
public:
	class Entry {
	public:
		float GetClipLength();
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

	int pad0[3];
	ECBase::ECDynArray<Entry> entries;
};
}

using namespace Animation;

// FUNCTION: 0x00813E60
float ModelAnimationTree::GetClipLength(void* node)
{
	float result = -1.0f;
	int idx = FindNode(node);
	if (idx != -1) {
		Entry* e;
		if ((unsigned)idx < entries.size()) {
			e = entries.first + idx;
		} else {
			e = &ECBase::ECDynArray<Entry>::s_default;
		}
		if (e != 0) {
			result = e->GetClipLength();
		}
	}
	return result;
}
