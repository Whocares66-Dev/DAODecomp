__forceinline double MaxWeight(double a, double b) { return a < b ? b : a; }
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T>
struct vector {
    vector(unsigned int n);
    void _Tidy() throw();
    int _Pad0;
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    unsigned size() const { return _Myfirst == 0 ? 0 : (unsigned)(_Mylast - _Myfirst); }
    __forceinline T& operator[](unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return _Myfirst[i]; }
    ~vector() { _Tidy(); }
};
}

class AnimBase {
public:
    virtual ~AnimBase();
    virtual void AddToScene(void* scene);
    virtual void RemoveFromScene();
    virtual bool SetHeraldryMap(unsigned char index, void* texture);
    virtual bool SetTintMask(void* meshName, void* texture);
    virtual bool ApplyMaterialOverrides(void* overrides);
    virtual bool AddModelByName(void* name, int flag);
    virtual void Unload();
    virtual void SetOpacity(float a, int b);
    virtual void SetTintColor();
    virtual void SetColorAlpha(float a);
    virtual void SetColor(void* vec4);
    virtual void ForwardModel134(int arg);
    virtual unsigned int GetModelStateBits();
    virtual void SetFlaggedMeshValue();
    virtual void ForwardModel37(unsigned param_1);
    virtual void UpdateModelLoads();
    virtual void LodLevelFromBand();
    virtual void ReleaseModelLod();
    virtual void SetModelFlags();
    virtual void ClearModelFlags();
    virtual bool SetWeaponTrailsEnabled(bool enabled);
    virtual bool PlayAnimationById(unsigned int animId, float speed, float startOffset, float weight, float blend, void* treeName, bool startRootMotion);
    virtual bool PlayAnimationByName(void* name, void* treeName, float speed, float startOffset, float weight, float blend);
    virtual bool StopAnimationById(int id);
    virtual bool StopAnimation(void* clip, void* tree);
    virtual void StopAll();
    virtual bool ForwardClipGroup40(void* clips, float a, float b);
    virtual bool StopClipGroup(void* clips);
    virtual bool SetSpeed(void* name, float rate, void* treeName);
    virtual bool SetAnimationTime(void* clip, float t, void* tree, int flag);
    virtual void ForwardAnimatable30(int arg);
    virtual void SetModelVisibleFlag();
    virtual bool SetBlendCurve(void* name, void* curve, bool fadeIn, void* treeName);
    virtual bool SetWeight(void* name, float weight, float blend, void* treeName);
    bool SetWeightById(unsigned int animId, float weight, float blendTime, void* extra);
};

class AnimWeightRequests {
public:
    struct Request {
        float weight;
        int kind;
    };
    AnimBase* owner;
    unsigned int animId;
    std::vector<Request> requests;
    bool started;
    static Request s_defaultRequest;

    __forceinline unsigned Size() { return requests._Myfirst ? (unsigned)(requests._Mylast-requests._Myfirst) : 0; }
    __forceinline Request& Get(std::vector<Request>* v, unsigned i) { if (i < v->size()) return (*v)[i]; return s_defaultRequest; }
    void Apply(float blendTime);
};

// FUNCTION: 0x007F4A50
void AnimWeightRequests::Apply(float blendTime)
{
    if (owner == 0) {
        return;
    }
    float prod = 0.0f;
    float scale = 1.0f;
    for (unsigned i = 0; i < requests.size(); ++i) {
        if (Get(&requests, i).kind == 1) {
            if (Get(&requests, i).weight > prod) prod = Get(&requests, i).weight;
        } else if (Get(&requests, i).kind == 2) {
            float f = Get(&requests, i).weight > 0.0f ? Get(&requests, i).weight : 0.0f;
            scale *= f;
        }
    }
    double positive = 0.0;
    if (0.0 < scale * prod) positive = scale * prod;
    prod = (float)(positive < 1.0 ? (0.0 < scale * prod ? scale * prod : 0.0) : 1.0);
    if (started) owner->SetWeightById(animId, prod, blendTime, 0);
    else started = owner->PlayAnimationById(animId, 1.0f, 0.0f, prod, blendTime, 0, false);
}
