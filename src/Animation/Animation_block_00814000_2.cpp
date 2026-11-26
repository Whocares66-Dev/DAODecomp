#include "ECBase/ECDynArray.h"
#include "dao_vc8_intrin.h"
#include "Gff4/TemplateView.h"  // verified class header (tools/adopt.py)
#include "Gff4/ListReader.h"  // verified class header (tools/adopt.py)
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)
#include "XMLParser2/XMLBuilderBase.h"

#pragma intrinsic(_ReadWriteBarrier)
void __cdecl _invalid_parameter_noinfo();
namespace Stub {
class NodeHolder {
public:
	void* GetDword_0x0();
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

// Isolate the companion declarations bundled with the verified headers.

inline double ReadDoubleAt(Gff4::StructReader* reader, int index, double def)
{
    unsigned tv[4];
    void* field = ((Gff4::TemplateView*)reader->GetTemplateView(tv))->GetFieldByIndex(index);
    return reader->ReadDouble(field, &def);
}

inline unsigned GetListCount(Gff4::ListReader* reader)
{
    unsigned* p = *(unsigned* volatile*)&reader->first;
    return p ? *p : 0;
}

namespace Animation {
class ModelAnimation {
public:
	int FindEventIndex(double t);
private:
	char pad0[0x38];
	Gff4::ListReader list38;
};
}

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace Animation {

class AnimationTreeBuilder : public XMLParser2::XMLBuilderBase {
public:
    struct Node {
        ECBase::ECString name;     // +0x00
        ECBase::ECString text;     // +0x1c
        float unk38;           // +0x38
        int unk3C;             // +0x3c
        int unk40;             // +0x40
        int unk44;             // +0x44
        int unk48;             // +0x48
    };
    struct NodeVector {
        int unk00;             // +0x00
        Node* begin;           // +0x04
        Node* end;             // +0x08
        int unk0C;             // +0x0c
        static Node s_default;
        __forceinline unsigned size() const { return begin == 0 ? 0 : (unsigned)(end - begin); }
        __forceinline Node& operator[](unsigned n) {
            if (!(n < size())) _invalid_parameter_noinfo();
            return begin[n];
        }
        __forceinline Node& At(unsigned n) {
            if (n < size()) return (*this)[n];
            return s_default;
        }
    };
    void LinkParents();
    __forceinline unsigned Count() { return nodesA.size(); }
    __forceinline Node& At(unsigned i) { return nodesA.At(i); }
private:
    NodeVector nodesA;         // +0x08
};

// From src/Animation/0x00814080_Animation_ModelAnimationTree_GetEntry.cpp
// FUNCTION: 0x00814080
void* ModelAnimationTree::GetEntry(void* name)
{
	int idx = FindNode(name);
	if (idx != -1) return &entries[(unsigned)idx];
	return 0;
}

// From src/Animation/0x00815EE0_Animation_ModelAnimation_FindEventIndex.cpp
// FUNCTION: 0x00815EE0
int Animation::ModelAnimation::FindEventIndex(double t)
{
	unsigned i = 0;
	Gff4::ListReader* lr = &list38;
	bool found = false;
	unsigned count = 0;
	int result = -1;
	if (lr->first != 0) {
		count = GetListCount(lr);
	}
	for (; !found && t > 0.0 && i < count; ++i) {
		Gff4::StructReader rd;
		rd = (const Gff4::StructReader&)lr->GetStructElement(i);
		double dv = ReadDoubleAt(&rd, 0, 0.0);
		if (t > dv) {
			result = (int)i;
		} else {
			found = true;
		}
	}
	return result;
}

// From src/Animation/0x00816DA0_Animation_AnimationTreeBuilder_LinkParents.cpp
// FUNCTION: 0x00816DA0
void AnimationTreeBuilder::LinkParents() {
    for (int i = 0; (unsigned)i < Count(); ++i) {
        for (int j = 0; (unsigned)j < (unsigned)At(i).unk44; ++j) {
            At(At(i).unk40 + j).unk48 = i;
        }
    }
}

}
