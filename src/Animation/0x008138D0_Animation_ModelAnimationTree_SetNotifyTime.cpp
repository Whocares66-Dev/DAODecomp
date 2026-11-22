#include "Graphics/IMemoryFootprint.h"
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace GraphicsStructures { class Object; }
namespace std {
template <class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    __forceinline unsigned size() const { return first == 0 ? 0 : last - first; }
    __forceinline T& operator[](unsigned i) {
        if (i >= size()) _invalid_parameter_noinfo();
        return first[i];
    }
};
}

namespace ECBase {
template <class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    __forceinline T& At(unsigned i) {
        if (i < this->size()) return (*this)[i];
        return s_default;
    }
};
}
namespace Animation {
class IModelAnimationTree : public Graphics::IMemoryFootprint {
};

class ModelAnimationTree : public Animation::IModelAnimationTree {
public:
	class Entry {
	public:
		int pad0[2];
        int tween;
        float weight;
        int unk10, unk14, unk18, unk1C;
        float rate;
        float notifyTime;
        int unk28;
        unsigned short clipId, playhead, unk30;
        bool alive;
	};

	virtual ~ModelAnimationTree();
	virtual void GetMemoryFootprint(int* bytes, int* other);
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
	virtual int CountClips();
	virtual bool GetClipNames(std::vector<unsigned int>* out);
	virtual unsigned char GetNodesWithClips(std::vector<unsigned int>& outVector);
	virtual void GetNodeNames(void* outVector);
	virtual bool BindClip(void* clipHandle, void* nodes, void* out);
	virtual void ClearClipIds();
	virtual int FindNode(const void* nameKey);
	virtual float GetWeight(int index);
	virtual bool IsActive(int index);
	virtual void DumpDebug(void* outLines);
	GraphicsStructures::Object* model;
    int pad0[2];
    ECBase::ECDynArray<Entry> entries;
};
}

using namespace Animation;

// FUNCTION: 0x008138D0
bool ModelAnimationTree::SetNotifyTime(void* name, float seconds)
{
    bool ok = false;
    int index = FindNode(name);
    if (index != -1) {
        Entry* entry = &entries.At(index);
        if (entry) {
            entry->notifyTime = seconds;
            ok = true;
        }
    }
    return ok;
}
