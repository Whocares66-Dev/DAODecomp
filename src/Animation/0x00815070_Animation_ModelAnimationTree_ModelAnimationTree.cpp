namespace Multithreading {
template <class T>
class SynchSafePointer {
public:
	SynchSafePointer(void* object);
	~SynchSafePointer();
	int pad0[2];
};
}

namespace std {
template <class T>
struct vector {
	vector(unsigned int count);
	~vector();
	int pad0[4];
};
}

namespace Animation {
class IModelAnimationTree {
public:
	~IModelAnimationTree();
};

class ModelAnimationTree : public IModelAnimationTree {
public:
	class EntryVector {
	public:
		EntryVector(unsigned int n);
		~EntryVector();
		int pad0[0x10];
	};
	ModelAnimationTree();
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
	virtual unsigned char GetNodesWithClips(void* outVector);
	virtual void GetNodeNames(void* outVector);
	virtual bool BindClip(void* clipHandle, void* nodes, void* out);
	virtual void ClearClipIds();
	virtual int FindNode(const void* nameKey);
	virtual float GetWeight(int index);
	virtual bool IsActive(int index);
	virtual void DumpDebug(void* outLines);
	int unk4;
	Multithreading::SynchSafePointer<int> unk8;
	EntryVector entries;
	std::vector<int> unk50;
};
}

using namespace Animation;

// FUNCTION: 0x00815070
ModelAnimationTree::ModelAnimationTree()
	: IModelAnimationTree(), unk4(0), unk8(0), entries(0), unk50(0)
{
}
