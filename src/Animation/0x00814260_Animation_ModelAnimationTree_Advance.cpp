#include "Animation/AnimationTree.h"  // verified class header (tools/adopt.py)
extern "C" void _ReadBarrier();
#pragma intrinsic(_ReadBarrier)
namespace Stub {
class NodeHolder {
public:
	int pad[2];
	int GetDword_0x0();
};
}

namespace GraphicsStructures {
class Object {
public:
	void ReleaseTrackRow(unsigned int slot);
};

class IFootprint {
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
	virtual void* vf3C();
};
}

namespace Animation {


class WeightTween {
public:
	int pad0[1];
};

class ModelAnimationTree {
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

		void RetireIfFinished(void* model, unsigned int flags);
		void Advance(double dt, unsigned int flags);
		void FireEvents(void* sink, void* nodeName, unsigned int flags, double dt);
	};

	virtual void Advance(double dt, bool fireEvents);
	void EntryRange(void** begin, void** end);

	GraphicsStructures::Object* model;
	Stub::NodeHolder unk8;
	Entry* entriesBegin;
	Entry* entriesEnd;
};
}

using namespace Animation;

// FUNCTION: 0x00814260
void ModelAnimationTree::Advance(double dt, bool fireEvents)
{
	int base = *(int*)(unk8.GetDword_0x0() + 0x18);
	AnimationTree* tree = (AnimationTree*)unk8.GetDword_0x0();
	GraphicsStructures::Object* obj = model;
	void* sink = ((GraphicsStructures::IFootprint*)((char*)obj + 8))->vf3C();
	Entry* p;
	Entry* end;
	((ModelAnimationTree*)((char*)this + 0x10))->EntryRange((void**)&p, (void**)&end);
	unsigned int index = 0;
	Entry* e = p;
	if (e < end) {
		p = (Entry*)(base + 8);
		do {
			unsigned int flags = *(unsigned int*)p;
			e->RetireIfFinished(obj, flags);
			e->unk30 = e->playhead;
			if (e->alive) {
				e->Advance(dt, flags);
				if (fireEvents == 1) {
					e->FireEvents(sink, tree->GetNodeName(index), flags, dt);
				}
			}
			p = (Entry*)((char*)p + 0x1c);
			e++;
			index++;
_ReadBarrier();
		} while (e < end);
	}
}
