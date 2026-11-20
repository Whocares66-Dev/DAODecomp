class TrackTree;
class TrackEntry;

namespace GraphicsStructures {
class Object {
public:
	int pad0[0x260 / 4];
	unsigned int unk260;
	int pad1[0x84 / 4];
	double unk2e8;
	void AcquireTrackRow(TrackTree* tree, TrackEntry* entry);
};
}

namespace Animation {
class AnimationManager {
public:
	virtual void vf00();
	virtual void vf04();
	virtual void vf08();
	virtual void vf0C();
	virtual double GetFrameDelta(bool flags);
	static AnimationManager* Get();
};

class WeightTween {
public:
	float Update(float dt);
	int unk0;
	float weight;
	float unk8;
	float unkC;
	float unk10;
	float unk14;
};

class IModelAnimationTree {};

class ModelAnimationTree : public IModelAnimationTree {
public:
	class Entry {
	public:
		int pad0[2];
		WeightTween tween;
		float rate;
		float unk24;
		int unk28;
		unsigned short clipId;
		unsigned short playhead;
		unsigned short unk30;
		bool alive;
	};

	void EntryRange(Entry** begin, Entry** end);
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

	GraphicsStructures::Object* model;
	int pad0[2];
	int pad1[4];
};
}

using namespace Animation;

void __cdecl _invalid_parameter_noinfo();
__declspec(noinline) void ModelAnimationTree::EntryRange(Entry** begin, Entry** end)
{
    Entry* first = reinterpret_cast<Entry*>(model);
    Entry* last = reinterpret_cast<Entry*>(pad0[0]);
    if (first && last - first) {
        if (first > last) _invalid_parameter_noinfo();
        if (first >= reinterpret_cast<Entry*>(pad0[0])) _invalid_parameter_noinfo();
        *begin = first;
        last = reinterpret_cast<Entry*>(pad0[0]);
        if (reinterpret_cast<Entry*>(model) > last) _invalid_parameter_noinfo();
        if (last - 1 > reinterpret_cast<Entry*>(pad0[0]) || last - 1 < reinterpret_cast<Entry*>(model)) _invalid_parameter_noinfo();
        if (last - 1 >= reinterpret_cast<Entry*>(pad0[0])) _invalid_parameter_noinfo();
        *end = last;
    } else {
        *begin = 0;
        *end = 0;
    }
}

// FUNCTION: 0x00814340
void ModelAnimationTree::UpdateWeights()
{
	GraphicsStructures::Object* obj = model;
	float dt;
	dt = (float)(AnimationManager::Get()->GetFrameDelta((bool)((~(unsigned char)(obj->unk260 >> 13)) & 1)) * obj->unk2e8);

	
    Entry* it;
    Entry* end;
    {
        Entry* begin;
        Entry* last;
        ((ModelAnimationTree*)&pad1)->EntryRange(&begin, &last);
        it = begin;
        end = last;
    }

	for (; it < end; ++it) {
		if (it->alive) {
			float w = it->tween.Update(dt);
			if (it->pad0[0] != 0 && w > 0.0f && it->clipId == 0xffff) {
				model->AcquireTrackRow(reinterpret_cast<TrackTree*>(this), reinterpret_cast<TrackEntry*>(it));
			}
		}
	}
}
