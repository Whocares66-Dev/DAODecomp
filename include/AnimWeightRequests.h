#pragma once

extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std {
template<class T> struct vector {
    vector(unsigned int n);
    void _Tidy() throw();
    int _Pad0;
    T* _Myfirst;
    T* _Mylast;
    T* _Myend;
    void resize(unsigned int n);
    unsigned size() const { return _Myfirst == 0 ? 0 : (unsigned)(_Mylast - _Myfirst); }
    __forceinline T& operator[](unsigned i) { if (!(i < size())) _invalid_parameter_noinfo(); return _Myfirst[i]; }
    ~vector() { _Tidy(); }
};
}

#ifndef DAO_ANIMBASE_DEFINED
#define DAO_ANIMBASE_DEFINED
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
    virtual void LodLevelFromBand(int level = 0, int flag = 0);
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
    static AnimBase* Create(int type);
    void SetBlendTreePriority(void* treeName, int position);
    bool SetWeightById(unsigned int animId, float weight, float blendTime, void* extra);
};

#endif

class AnimBase;

class AnimWeightRequests {
public:
    struct Request { float weight; int kind; };
    static Request s_defaultRequest;
    __forceinline unsigned Size() { return requests._Myfirst ? (unsigned)(requests._Mylast-requests._Myfirst) : 0; }
    __forceinline Request& Get(std::vector<Request>* v, unsigned i) { if (i < v->size()) return (*v)[i]; return s_defaultRequest; }
    void Apply(float blendTime);
    ~AnimWeightRequests();
    AnimWeightRequests(AnimBase* owner, unsigned int animId);
    void SetRequest(unsigned int slot, int mode, float weight, float blendTime);
    AnimBase* owner;  // +0x0 own, 1 files; also: ? owner (own, 2 files)
    unsigned int animId;  // +0x4 own, 3 files
    std::vector<Request> requests;  // +0x8 own, 2 files; also: std::vector<Request> requests (own, 1 files), std::vector<AnimWeightRequests::Request> requests (structs.csv, 1 files); overlapped by weaker: bool started +0x9
    bool started;  // +0x18 own, 2 files
    char pad_0019[0xF];  // +0x19 to the end, unproven
};
