namespace Multithreading {
template <class T>
class SynchSafePointer {
public:
	SynchSafePointer(void* object);
	~SynchSafePointer();
	int pad0[2];
};
}

namespace GraphicsStructures {
class Object {
public:
	void ReleaseTrackRow(unsigned int slot);
};
}

namespace Animation {
class WeightTween {
public:
	WeightTween();
	~WeightTween();
	void SetImmediate(float value);
	int pad0[1];
};

class ModelAnimationTree {
public:
	class Entry : public Multithreading::SynchSafePointer<int> {
	public:
		void RetireIfFinished(void* model, unsigned int flags);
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
};
}

using namespace Animation;

// FUNCTION: 0x00811C70
void ModelAnimationTree::Entry::RetireIfFinished(void* model, unsigned int flags)
{
	if (alive) {
		float zero = 0.0f;
		int keep = ((flags & 1) == 0) || playhead != 0xffff || weight > zero;
		unsigned char keepByte = (unsigned char)keep;
		*(unsigned char*)&alive = keepByte;
		if (!keepByte) {
			tween.SetImmediate(0.0f);
			unk24 = -1.0f;
			((GraphicsStructures::Object*)model)->ReleaseTrackRow(clipId);
			clipId = 0xffff;
		}
	}
}
