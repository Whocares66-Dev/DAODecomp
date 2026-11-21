namespace GraphicsStructures { class Object; }
// best attempt, score 89 (0 = match), Claude Haiku (subscription): Score 89 (126 bytes vs 134), first difference at +0x2 (this register). Matched: control flow in the shape of the original: idx == -1 goes to the shared exit; the s_default path jumps past the element null test straight to cmp [ecx],0; the element null test (e == 0) and the pad0 == 0 path both go to one shared 'mov byte ptr [out],0; return result' exit (goto done); the flag path returns with its own epilogue. Remaining: (1) original keeps this in edi and idx/e in esi; ours keeps this in esi, e in edi, and idx in ecx (idx is not live across a call in our build). (2) Because of that, the original reloads entries.first from [edi+0x14] in the element add (no cached copy); ours caches it in edi. (3) The zero store is 'xor al,al; mov [ecx],al' in the original, ours 'mov byte ptr [eax],0'. Tried without change of score: Entry* e declared before result/idx; if/else swapped (s_default in the then-branch); element address as (char*)first + idx*sizeof(Entry). Tried with change: the plain 'if (e == 0) return false' shape scored 103 (the shared exit lowered it to 89). Suspect: VC8 picks the callee-saved register for this vs idx from something in the original source that is live across the FindNode virtual call, not from declaration order. Best code: scratch/0x00813EE0/best.cpp (score 89).
namespace Stub {
int GetDword_0x0();
}

namespace Animation {
class ModelAnimation {
public:
	void Load();
	__forceinline unsigned char IsAdditive() { Load(); return flag2D; }
	int pad0[11];
	unsigned char pad1;
	unsigned char flag2D;
};
}

void __cdecl _invalid_parameter_noinfo();
namespace ECBase {
template<class T> class ECDynArray {
public:
    unsigned size() const { return first == 0 ? 0 : (unsigned)(last - first); }
    T& vec_at(unsigned index) {
        if (!(index < size())) _invalid_parameter_noinfo();
        return first[index];
    }
    T& operator[](unsigned index) {
        if (index < size()) return vec_at(index);
        return s_default;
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
		ModelAnimation* animation;
		int unk4;
		ModelAnimation* GetDword_0x0();
        __forceinline unsigned char IsAdditive() {
            if (animation) return GetDword_0x0()->IsAdditive();
            return 0;
        }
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

// FUNCTION: 0x00813EE0
bool ModelAnimationTree::IsAdditive(void* node, unsigned char* out)
{
    bool result = false;
    int idx = FindNode(node);
    Entry* e = 0;
    if (idx != -1) e = &entries[idx];
    if (e) {
        result = true;
        *out = e->IsAdditive();
    }
    return result;
}
