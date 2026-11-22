#pragma once
#include <xmmintrin.h>
extern "C" void _invalid_parameter_noinfo();
namespace std {
template<class T> class vector {
public:
    int _Alval; T* _Myfirst; T* _Mylast; T* _Myend;
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    void resize(unsigned int n);
    unsigned int size() const { return _Myfirst == 0 ? 0 : (unsigned int)(_Mylast - _Myfirst); }
    __forceinline T& operator[](unsigned int i);
};
}
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    ECDynArray(unsigned int n) : std::vector<T>(n) {}
    void DeleteAll(bool freeStorage);
    static T s_default;
    __forceinline T& operator[](unsigned int i) { if (i < size()) return std::vector<T>::operator[](i); return s_default; }
};
}
namespace std { template<class T> __forceinline T& vector<T>::operator[](unsigned int i) { if (i < size()) { if (!(i < size())) _invalid_parameter_noinfo(); return _Myfirst[i]; } return ECBase::ECDynArray<T>::s_default; } }
namespace Gff4 {
class TemplateView { public: void* FindFieldById(unsigned int); };
class StructReader { public:
    TemplateView* GetTemplateView(void* out);
    void* ReadList(void* out, void* field);
    float ReadFloat(void* field, float* value);
    unsigned char ReadByte(void* field, unsigned char* value);
};
class ListReader { public:
    unsigned int* count; int pad[3];
    void* GetStructElement(void* out, unsigned int index);
    unsigned int GetCount() { return count ? *count : 0; }
    ~ListReader() {}
};
}
struct __declspec(align(16)) Vec4 { float x, y, z, w; };
struct Quaternion { static void* RotateVector(void* out, void* q, void* v); };
namespace FacialAnimation { class FacialAnimationPlayer; }
struct CutscenePlayer {
    int pad0[0x94 / 4];
    int state;
    int pad98[2];
    Vec4 stagePosition;
    Vec4 stageOrientation;
    // Some matched sources supply their own trailing layout at stageOrientation.
#ifndef stageOrientation
    char padC0[0x119 - 0xC0];
    bool playedThrough;
    char pad11A[0x1B4 - 0x11A];
    bool skipped;
#endif
};
namespace EC { namespace Cutscene {
class Curve { public: Curve(void*); float ValueAt(float); char pad[0x2c]; };
class Actor {
public:
    class ActionSpeakLine;
    FacialAnimation::FacialAnimationPlayer* GetFacialAnimationPlayer();
    void* GetStagePlacePosition(void* out, void* placeTag);
    bool SnapToWalkmesh(float* position);
    class Action {
    public:
        Action(Gff4::StructReader* reader, Actor* actor);
        virtual ~Action();
        virtual void Update(float dt, float tLocal);
        virtual void Reset();
        virtual void Stop();
        virtual void SetPaused(bool paused);
        virtual void CollectDependencies(void* actorList);
        virtual void vf18();
        virtual int WantsSubsteps();
        virtual void OnBind();
        float EvalCurve(int curveIndex, float tLocal);
        void LoadCurves(void* gffStruct);
        float GetGroundDelta(void* placePosition);
        float start; float stop; unsigned char type; unsigned char category;
        unsigned short pad0E; Actor* actor; bool firstFrame; char pad15[3];
        std::vector<Curve*> curves;
    };
    int pad0[0x150 / 4]; CutscenePlayer* player;
};
} }


