namespace GraphicsStructures {
class Sink {
public:
	virtual void vf00();
	virtual void vf04();
	virtual void vf08();
	virtual void vf0C();
	virtual void vf10();
	virtual void vf14();
	virtual void vf18();
	virtual void vf1C();
	virtual void vf20();
	virtual void vf24();
	virtual void vf28();
	virtual void vf2C();
	virtual void vf30();
	virtual void vf34();
	virtual void vf38();
	virtual void* GetSinkHandle();
};

class Object {
public:
	int pad0[2];
	Sink sink;
	void ResetClipKeyCursors(void* clipEntry);
};
}

struct NodeRec { int pad[2]; unsigned int flags; int pad2[4]; };
namespace Animation {
class AnimationTree {
public:
	int pad0[6];
	NodeRec* records;
	void* GetNodeName(unsigned int index);
};
}

namespace Stub {
class NodeHolder {
public:
	Animation::AnimationTree* GetDword_0x0();
	int pad0[2];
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

namespace Animation {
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

		void SetTime(float* seconds);
		void SetPreviousTime(float* seconds);
		void FireEvents(void* sink, void* nodeName, unsigned int flags, double dt);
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
	Stub::NodeHolder unk8;
	ECBase::ECDynArray<Entry> entries;
};
}

using namespace Animation;

// FUNCTION: 0x00813B00
bool ModelAnimationTree::Seek(void* name, float seconds, bool fireEvents)
{
	int idx = FindNode(name);
	NodeRec* records = unk8.GetDword_0x0()->records;
	if (idx != -1) {
		Entry* e;
		if ((unsigned int)idx < entries.size()) {
			e = entries.first + idx;
		} else {
			e = &ECBase::ECDynArray<Entry>::s_default;
		}
		if (e != 0) {
			model->ResetClipKeyCursors(e);
			e->unk30 = e->playhead;
			e->SetTime(&seconds);
			if (fireEvents && e->alive && e->weight > 0.0f) {
				e->FireEvents(model->sink.GetSinkHandle(), unk8.GetDword_0x0()->GetNodeName(idx), records[idx].flags, 0.10000000149011612);
				e->SetPreviousTime(&seconds);
			}
			return true;
		}
	}
	return false;
}
