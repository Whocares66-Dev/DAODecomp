#include <xmmintrin.h>
#include "EC/Cutscene/Curve.h"  // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace EC { namespace Cutscene {  } }
#include <vector>
namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    static T s_default;
    __forceinline T& operator[](unsigned i) {
        if (i < this->size()) return std::vector<T>::operator[](i);
        return s_default;
    }
};
}
struct __declspec(align(16)) Vector3 { float x,y,z,w; };
namespace Math { typedef Vector3 Vector4f; }
struct Quaternion {
    float x,y,z,w;
    static Vector3* RotateVector(Vector3*, const Quaternion*, const Vector3*);
};
class CutscenePlayer {
public:
    int pad0[0xa0/4];
    Math::Vector4f stagePosition;
    Quaternion stageOrientation;
    int pad1[(0x1dc-0xc0)/4];
    ECBase::ECDynArray<EC::Cutscene::Curve*> lodCurves;
    int pad2;
    Math::Vector4f lodOriginPos;
    Quaternion lodOriginOri;
    float* SampleLodPosition(float* out,float time);
};
static __forceinline void Sample(Vector3& v,EC::Cutscene::Curve*& x, EC::Cutscene::Curve*& y, EC::Cutscene::Curve*& z, float time) {
    float a=x->ValueAt(time);
    float b=y->ValueAt(time);
    float c=z->ValueAt(time);
    v.x=a; v.y=b; v.z=c;
}
// FUNCTION: 0x007D2CF0
float* CutscenePlayer::SampleLodPosition(float* out,float time) {
    if (lodCurves.size() != 3) {
        out[0]=stagePosition.x; out[1]=stagePosition.y; out[2]=stagePosition.z; return out;
    }
    Vector3 pos;
    Sample(pos,lodCurves[0],lodCurves[1],lodCurves[2],time);
    Vector3 buf;
    Vector3* r=Quaternion::RotateVector(&buf,&lodOriginOri,&pos);
    *(__m128*)&pos=_mm_add_ps(*(__m128*)&lodOriginPos,*(__m128*)r);
    r=Quaternion::RotateVector(&buf,&stageOrientation,&pos);
    *(__m128*)out=_mm_add_ps(*(__m128*)&stagePosition,*(__m128*)r);
    return out;
}
