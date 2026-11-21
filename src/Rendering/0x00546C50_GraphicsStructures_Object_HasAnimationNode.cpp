namespace std {
template<class Char> class basic_string {
public:
    int unk0;
    union { Char buf[8]; const Char* ptr; };
    unsigned size;
    unsigned cap;
    const Char* c_str() const;
};
typedef basic_string<wchar_t> wstring;
template<class Char> const Char* basic_string<Char>::c_str() const { return cap >= 8 ? ptr : buf; }
}

namespace Animation {
class IModelAnimationTree {
public:
};

class ModelAnimationTree : public Animation::IModelAnimationTree {
public:
	virtual ~ModelAnimationTree();
	virtual void GetMemoryFootprint(unsigned int* bytes, unsigned int* other);
	virtual void* GetTreeHandle(void* out);
	virtual void* GetEntry(void* name);
	virtual bool SetWeight(void* node, float target, float blend);
	virtual bool SetWeightEased(void* name, float target, float blend);
	virtual bool SetWeightCurve(void* node, void* curve, bool fadeIn);
	virtual void GetWeightByName(void* a);
	virtual bool SetNotifyTime(void* name, float seconds);
	virtual void Advance(double dt, bool fireEvents);
	virtual void UpdateWeights();
	virtual void GetTreeName(void* a);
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
	virtual void CountClips(void* a);
	virtual void* GetClipNames(void* out);
	virtual void GetNodesWithClips(void* a);
	virtual void GetNodeNames(void* a);
	virtual bool BindClip(void* clipHandle, void* nodes, void* out);
	virtual void ClearClipIds(void* a);
	virtual int FindNode(const void* nameKey);
	virtual float GetWeight(int index);
	virtual bool IsActive(int index);
	virtual void DumpDebug(void* outLines);
	int pad0[5];
};
}


extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    T& operator[](unsigned int i) {
        if (!(i < size())) {
            _invalid_parameter_noinfo();
        }
        return first[i];
    }
    T& At(unsigned int i) {
        if (i < size()) {
            return (*this)[i];
        }
        return s_default;
    }
    static T s_default;
};
}



namespace GraphicsStructures {
class Object {
public:
    virtual ~Object();
    virtual void vfunction1();
    virtual void GetAnimationTask();
    virtual void UpdateAnimationNow();
    virtual void FindNodeByName();
    virtual Animation::ModelAnimationTree* FindAnimationTree(const void* name);
    virtual void AddAnimationTree();
    virtual void RemoveAnimationTree();
    virtual void PlayAnimationNode();
    virtual void StopAnimationNode();
    virtual void SetAnimationNodeSpeed();
    virtual void SetAnimationScale();
    virtual void SetAnimationScaleVector();
    virtual void GetAnimationScaleVector();
    virtual void SeekAnimationNode();
    virtual void GetAnimationNodeTime();
    virtual void PlayAnimationNodes();
    virtual void StopAnimationNodes();
    virtual void SetAnimationNodeWeight();
    virtual void SetAnimationNodeWeightEased();
    virtual void SetAnimationNodeWeightCurve();
    virtual void GetAnimationNodeWeight();
    virtual void SetAnimationNodeNotifyTime();
    virtual void GetAnimationNodeClipName();
    virtual void RemoveAllAnimationTrees();
    virtual void UpdatePhase();
    virtual void* GetCurrentScene();
    virtual void GetClipLength();
    virtual void IsAnimationNodeAdditive();
    virtual void IsAnimationNodeOverride();
    virtual bool IsAnimationNodeLooping(const void* clipName, const void* treeName);
    virtual void vf7C();
    virtual bool HasAnimationNode(const std::wstring& treeName, const std::wstring& nodeName);
    virtual void AddDependent();
    virtual void RemoveDependent();
    virtual void SetApplyAnimationTrees();
    virtual void SetAnimationSpeed(double speed);
    virtual void IsVisible();
    virtual void TakeNewOrSwappedFlag();
    virtual void ResetHeadBaseNodeToRest();
    virtual void CountPlayingAnimationEntries();
private:
    int pad0[(0x17c - 4) / 4];
    ECBase::ECDynArray<Animation::ModelAnimationTree*> animationTrees;
};
}

// FUNCTION: 0x00546C50
bool GraphicsStructures::Object::HasAnimationNode(const std::wstring& treeName, const std::wstring& nodeName)
{
    bool found = false;
    if (nodeName.size != 0) {
        Animation::ModelAnimationTree* tree = FindAnimationTree(&nodeName);
        if (tree != 0) {
            const wchar_t* name = treeName.cap >= 8 ? treeName.ptr : treeName.buf;
            found = tree->HasNode(name);
        }
    } else {
        unsigned i = 0;
        while (i < animationTrees.size() && !found) {
            Animation::ModelAnimationTree* tree = animationTrees.At(i);
            found = tree->HasNode(treeName.c_str());
            ++i;
        }
    }
    return found;
}
