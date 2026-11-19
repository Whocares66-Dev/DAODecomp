namespace GraphicsStructures {
class Object {
public:
	void ReleaseTrackRow(unsigned int slot);
	void ResetClipKeyCursors(void* clipEntry);
};
}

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

namespace Stub {
class NodeHolder {
public:
	void* GetDword_0x0();
};
}

namespace Animation {
class ModelAnimation {
public:
	int FindEventIndex(double t);
};

class IModelAnimationTree {
public:
};

class ModelAnimationTree : public Animation::IModelAnimationTree {
public:
	class Entry {
	public:
		int pad0[2];
		int tween;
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

		float GetClipLength();
		void SetTime(float* seconds);
		void SetPreviousTime(float* seconds);
		void* GetDword_0x0();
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

// FUNCTION: 0x00813D70
bool ModelAnimationTree::PlayNode(void* node, float speed, float startTime)
{
	int idx = FindNode(node);
	if (idx != -1) {
		ModelAnimationTree::Entry* e;
		if ((unsigned)idx < entries.size()) {
			e = entries.first + idx;
		} else {
			e = &ECBase::ECDynArray<Entry>::s_default;
		}
		if (e != 0) {
			double t = speed * 65535.0;
			e->alive = true;
			e->rate = (float)(t / e->GetClipLength());
			e->SetTime(&startTime);
			e->SetPreviousTime(&startTime);
			if (e->pad0[0] != 0) {
				e->unk28 = ((ModelAnimation*)((Stub::NodeHolder*)e)->GetDword_0x0())->FindEventIndex(startTime);
			} else {
				e->unk28 = -1;
			}
			e->unk24 = -1.0f;
			model->ResetClipKeyCursors(e);
			return true;
		}
	}
	return false;
}
