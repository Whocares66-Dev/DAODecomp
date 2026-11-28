#include "Math/Vector4f.h"
// Verified header declarations expanded to add methods needed by this
// destructor.

#include <dao_x87.h>
#include <math.h>
#include <xmmintrin.h>

struct Vector3
{
    void *CopyXYZ(void *src);
    static float ToAngle(const Vector3 &v);
    static float Elevation(const Vector3 *v);
    float x, y, z;
    Vector3()
    {
    }
    Vector3(float x, float y, float z) : x(x), y(y), z(z)
    {
    }
    static __forceinline Vector3 *UnitX()
    {
        static Vector3 s_vector(1.0f, 0.0f, 0.0f);
        return &s_vector;
    }
    static __forceinline Vector3 *UnitY()
    {
        static Vector3 s_vector(0.0f, 1.0f, 0.0f);
        return &s_vector;
    }
    static __forceinline Vector3 *UnitZ()
    {
        static Vector3 s_vector(0.0f, 0.0f, 1.0f);
        return &s_vector;
    }
    static Vector3 *Normalized(Vector3 *__restrict out, const Vector3 *v);
    static int Equals(const Vector3 *a, const Vector3 *b);
    static Vector3 *NormalizedOrXAxis(Vector3 *out, const Vector3 *in);
    __forceinline void SetX(float value)
    {
        x = value;
    }
    __forceinline void SetYZ(float y, float z)
    {
        this->y = y;
        this->z = z;
    }
};

struct __declspec(align(16)) AxisVector3
{
    float x, y, z;
};

struct Vec4
{
    float x, y, z, w;
};

class Quaternion
{
  public:
    static Quaternion *Multiply(Quaternion *out, const Quaternion &a, const Quaternion &b);
    static Vector3 *RotateVector(Vector3 *out, const Quaternion *q, const Vector3 *v);
    static Vec4 *RotateVector4(Vec4 *out, const Quaternion *q, const Vec4 *v);
    Quaternion *FromAxisAngle(const float *axis, float angle);
    void Conjugate(Quaternion *__restrict out);
    void GetXAxis(float *out);
    void GetYAxis(float *out);
    void GetZAxis(float *out);
    Vector3 *GetYAxis(Vector3 *out);
    Vector3 *GetZAxis(Vector3 *out);
    static Quaternion *__cdecl FromDirectionZUp(Quaternion *out, const Math::Vector4f *dir);
    Quaternion()
    {
    }
    Quaternion(float x, float y, float z, float w) : x(x), y(y), z(z), w(w)
    {
    }
    static Quaternion FromTo(const Vector3 *from, const Vector3 *to);
    static Quaternion FromYawPitchRoll(float yaw, float pitch, float roll);
    static float Yaw(Quaternion *q);
    static float Pitch(Quaternion *q);
    Quaternion &operator=(const Quaternion &o)
    {
        x = o.x;
        y = o.y;
        z = o.z;
        w = o.w;
        return *this;
    }
    AxisVector3 GetXAxis();
    static float Roll(Quaternion q);
    static Quaternion *FromYawPitchRoll(Quaternion *__restrict out, float x, float y, float z);
    void RotateTwoVectors(const Vector3 &in0, const Vector3 &in1, Vector3 &out0, Vector3 &out1);
    void Normalize();
    Quaternion Negate();
    float x; // +0x0 own, 7 files; also: ? x (own, 75 files), ? v (used, 2 files)
    float y; // +0x4 own, 21 files; also: ? y (own, 61 files)
    float z; // +0x8 own, 21 files; also: float x, y, z (own, 9 files), float x,y,
             // z (own, 1 files), ? z (own, 51 files)
    float w; // +0xC own, 34 files [width from tsv]; also: float w (own, 22
             // files), ? w (own, 23 files), float x,y,z, w (used, 2 files)
};

#include <windows.h>
#undef Yield
#undef FindResource
namespace std
{
struct wstring
{
    unsigned unk0;
    int buffer[4];
    unsigned size;
    unsigned capacity;
    __forceinline wstring(const wstring &, const wchar_t *, wstring *&);
    wstring();
    wstring(const wchar_t *);
    wstring(const wstring &);
    ~wstring();
    wstring &operator=(const wstring &);
    wstring operator+(const wchar_t *) const;
    wstring &append(const wstring &);
    wstring &append(const wchar_t *);
};
} // namespace std
class ResourceIndex
{
  public:
    bool FUN_004C0F10(std::wstring *, int);
};
class ResourceWrapper
{
  public:
    int unk0;
    ResourceIndex index;
};
namespace ECResMan
{
class ResourceSource
{
  public:
    int unk0;
    std::wstring name;
    bool Lock(bool);
    bool Unlock();
};
class ResMan
{
  public:
    void LoadRim(std::wstring *, bool, int, int, int, int, int);
    int GetRimLoadState(std::wstring *);
    void ReleaseResource(void *);
    void *FindResource(void *, void *, int, bool);
    void *FindResource();
};
ResMan *Manager();
ResMan *__stdcall Manager(void *, int, int, int);
} // namespace ECResMan
class Resource
{
  public:
    std::wstring name;
    union {
        ECResMan::ResourceSource *source;
        ResourceWrapper *wrapper;
    };
    char pad20[0x10];
    int size;
    int UpdateLoadState();
    void *GetBuffer();
    void AddReference();
};
#include "Stub.h"
#include "Multithreading/SynchSafePointer.h"
namespace ECBase
{
class ECString
{
  public:
    int pad[6];
    void Assign(const wchar_t *);
};
} // namespace ECBase
namespace Multithreading
{
void Yield();
DWORD GetCurrentThreadId();
} // namespace Multithreading
struct ResName
{
    int pad0[5];
    int unk14;
};
extern int DAT_00AF0464;
class CCObject;
class IGUISystem;
class CClientExoApp
{
  public:
    int GetGameMode();
    CCObject *GetObjectById(unsigned);
    int pad0[0x158 / 4];
    IGUISystem *guiSystem;
};
extern DWORD g_graphicsThreadId;
extern CClientExoApp *g_clientExoApp;
class AddInsManager
{
  public:
    bool IsModuleAddInEnabled(const std::wstring &);
    void FindAddInFolder(const std::wstring &, bool *, bool *, bool *);
};
class EclipseGame
{
  public:
    static EclipseGame *Get();
    AddInsManager *GetAddInManager();
    void SetCurrentScene(void *);
    void DestroyScene(void *);
};
std::wstring ConcatWString(const wchar_t *, const std::wstring &);
void FUN_004C35F0(void *, const wchar_t *, void *);
namespace ECFileAccess
{
class Aliases
{
  public:
    static Aliases *Get();
    const std::wstring &Find(const std::wstring &);
};
} // namespace ECFileAccess

class Resources
{
  public:
    int State();
    int LockSource();
    int UnlockSource();
    std::wstring GetSourceName();
    bool SourceIsRim();
    void *Data();
    int Size();
    std::wstring GetName();
    void Release();
    void Assign(void *other);
    void *Resources_copy(void *other);
    Resources &operator=(const Resources &other);
    static bool WaitLoaded(Resources *self);
    static void *FindNoWait(void *out, void *name, unsigned int mode);
    static void *FindFast(void *out, void *name);
    ~Resources()
    {
        Release();
    }
    Resources(const Resources &other);
    Resources();
    static Resources FindNoWait(void *name, unsigned int mode);
    static Resources FindFast(void *name);
    static Resources Find(void *name, unsigned int mode);
    static std::wstring __stdcall BuildModulePath(const std::wstring &, unsigned char);
    static void LoadCoreRimFiles();
    static bool AreCoreRimFilesLoaded();
    static unsigned s_coreRimCount;
    static int s_coreRimTags[4];
    static const wchar_t *s_coreRimNames[4];
    static std::wstring __stdcall BuildPackagePath(const std::wstring &);
    static void *__stdcall BuildPackagePath(void *, void *);
    static std::wstring __stdcall BuildPackageFolder(const std::wstring &, const std::wstring &);
    Resource *resource; // +0x00
};

namespace EC
{
namespace Cutscene
{
class Actor;
class Curve;
} // namespace Cutscene
} // namespace EC
extern "C" void __cdecl _invalid_parameter_noinfo();
namespace std
{
// Scalar vector storage has the common non-throwing cleanup implementation.
template <class T> class vector
{
  public:
    int unk0;
    T *first;
    T *last;
    T *end;
    unsigned Size() const
    {
        if (first)
            return (unsigned)(last - first);
        return 0;
    }
    void _Tidy();
    ~vector()
    {
        _Tidy();
    }
};
template <> class vector<void *>
{
  public:
    int unk0;
    void **first;
    void **last;
    void **end;
    void _Tidy() throw();
    ~vector()
    {
        _Tidy();
    }
};
template <> class vector<float>
{
  public:
    int unk0;
    float *first;
    float *last;
    float *end;
    ~vector()
    {
        ((vector<void *> *)this)->_Tidy();
    }
};
template <> class vector<unsigned>
{
  public:
    int unk0;
    unsigned *first;
    unsigned *last;
    unsigned *end;
    ~vector()
    {
        ((vector<void *> *)this)->_Tidy();
    }
};
template <> class vector<EC::Cutscene::Actor *>
{
  public:
    int unk0;
    EC::Cutscene::Actor **first;
    EC::Cutscene::Actor **last;
    EC::Cutscene::Actor **end;
    ~vector()
    {
        ((vector<void *> *)this)->_Tidy();
    }
};
template <> class vector<EC::Cutscene::Curve *>
{
  public:
    int unk0;
    EC::Cutscene::Curve **first;
    EC::Cutscene::Curve **last;
    EC::Cutscene::Curve **end;
    ~vector()
    {
        ((vector<void *> *)this)->_Tidy();
    }
};
template <> class vector<wstring>
{
  public:
    int unk0;
    wstring *first;
    wstring *last;
    wstring *end;
    ~vector();
    unsigned Size() const
    {
        if (first)
            return (unsigned)(last - first);
        return 0;
    }
    class iterator
    {
      public:
        vector *owner;
        wstring *ptr;
        iterator(vector *o, wstring *p) : owner(o), ptr(p)
        {
        }
        wstring &operator*() const
        {
            if (!(ptr < owner->last))
                _invalid_parameter_noinfo();
            return *ptr;
        }
        iterator &operator++()
        {
            if (!(ptr < owner->last))
                _invalid_parameter_noinfo();
            ++ptr;
            return *this;
        }
        bool operator!=(const iterator &other) const
        {
            if (owner != other.owner)
                _invalid_parameter_noinfo();
            return ptr != other.ptr;
        }
    };
    iterator begin()
    {
        wstring *p = first;
        if (p > last)
            _invalid_parameter_noinfo();
        return iterator(this, p);
    }
    iterator finish()
    {
        wstring *p = last;
        if (first > p)
            _invalid_parameter_noinfo();
        return iterator(this, p);
    }
};
std::wstring operator+(const std::wstring &, const wchar_t *);
__forceinline wstring::wstring(const wstring &lhs, const wchar_t *rhs, wstring *&result)
{
    typedef wstring *(__thiscall * Proc)(const wstring &, wstring *, const wchar_t *);
    result = ((Proc)&std::operator+)(lhs, this, rhs);
}
__forceinline const wstring &ConcatValue(const wstring &, wstring *const &result)
{
    return *result;
}

} // namespace std
namespace ECBase
{
template <class T> class ECDynArray
{
  public:
    int unk0;
    T *first;
    T *last;
    T *end;
    static T s_default;
    unsigned Size() const
    {
        if (first)
            return (unsigned)(last - first);
        return 0;
    }
    T &operator[](unsigned i)
    {
        if (i < Size())
            return GetAt(i);
        return s_default;
    }
    __forceinline T &GetAt(unsigned i)
    {
        if (!(i < Size()))
            _invalid_parameter_noinfo();
        return first[i];
    }
    ~ECDynArray()
    {
        ((std::vector<T> *)this)->std::vector<T>::~vector();
    }
    void DeleteAll(bool);
};
} // namespace ECBase
namespace EC
{
namespace Cutscene
{
class Actor
{
  public:
    void Reset();
    ~Actor();
};
class Curve;
} // namespace Cutscene
} // namespace EC
class SoundManager
{
  public:
    static SoundManager *Get();
    unsigned char UnloadProject(void *, unsigned char);
};
namespace Multithreading
{
}
namespace Animation
{
class AnimationTree;
class AnimationManager
{
  public:
    static AnimationManager *Get();
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual Multithreading::SynchSafePointer<AnimationTree> GetTree(const std::wstring *);
};
} // namespace Animation
namespace Graphics
{
class IAnimatable
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void AddTree(Multithreading::SynchSafePointer<Animation::AnimationTree>);
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void Reset();
};
class IBaseObject
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void SetPlaceXYZ(const Vector3 *);
    virtual void vf18();
    virtual void SetOrientation(const Quaternion *);
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual IAnimatable *AsAnimatable();
};
} // namespace Graphics
namespace SmartData
{
class Attribute
{
  public:
    int Get();
    int unk0;
};
} // namespace SmartData
namespace EC
{
class ChunkManager
{
  public:
    int pad0[0x560 / 4];
    bool useViewers;
    char pad561[0x1f];
    bool unk580;
};
} // namespace EC
class CCArea
{
  public:
    int unk0;
    SmartData::Attribute id;
    int pad8[(0x658 - 8) / 4];
    EC::ChunkManager *chunkManager;
    void ResumeAfterCutscene();
};
namespace Renderer
{
class LightManagerDefault
{
  public:
    char pad0[0x121];
    bool useLightSubsets;
    void MarkLayoutChanged();
};
} // namespace Renderer
namespace Graphics
{
class ISceneInstance
{
  public:
    Renderer::LightManagerDefault *GetManager(int);
};
} // namespace Graphics
class CCCreature;
class CCPlaceable;
class CCObject
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual CCCreature *AsCreature();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual CCPlaceable *AsPlaceable();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();
    virtual void vfE0();
    virtual void vfE4();
    virtual void vfE8();
    virtual void vfEC();
    virtual void vfF0();
    virtual void vfF4();
    virtual void vfF8();
    virtual void vfFC();
    virtual void vf100();
    virtual void AddToScene(Graphics::ISceneInstance *);
    virtual void ResetVisualState();
    int pad4[(0x120 - 4) / 4];
    Vec4 position;
    Vec4 orientation;
    char pad140[0x23d - 0x140];
    bool notHeldByCutscene;
    void SetPosition(const void *, bool);
    void SetOrientation(const void *);
    void SetModelRoom();
    CCArea *Area();
    Graphics::IBaseObject *GetModelObject();
};
class CCCreature : public CCObject
{
  public:
    void ReattachAreasOfEffect(const void *, int);
};
class CCPlaceable : public CCObject
{
};
class IGUISystem
{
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
    virtual bool Hide(int);
};
namespace Eclipse
{
class IGraphicsInternal
{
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
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();
    virtual void vfE0();
    virtual void vfE4();
    virtual void vfE8();
    virtual void vfEC();
    virtual void vfF0();
    virtual void vfF4();
    virtual void vfF8();
    virtual void vfFC();
    virtual void vf100();
    virtual void vf104();
    virtual void vf108();
    virtual void ClearCutsceneRunning();
};
} // namespace Eclipse
extern Eclipse::IGraphicsInternal *g_graphics;
struct FrameBufferEffects
{
    int pad0[4];
    bool dirty;
};
extern FrameBufferEffects *g_currentFrameBufferEffects;
extern float g_shadowRangeOverrideSq;

class CutscenePlayer
{
  public:
    struct BindRecord
    {
        unsigned objectId;
        Vector3 position, facing, finalPos;
        Quaternion finalOri;
        bool putBack;
        std::vector<std::wstring> animationTreeNames;
    };
    static BindRecord s_emptyBindRecord;
    CCArea *area;
    int pad4[6];
    Graphics::ISceneInstance *scene;
    Graphics::ISceneInstance *savedScene;
    float savedShadowRangeSq;
    int unk28;
    std::wstring unk2C, stageResRef;
    int pad64[(0x94 - 0x64) / 4];
    int state;
    unsigned char unk98;
    char pad99[7];
    __m128 stagePosition;
    Quaternion stageOrientation;
    Resources field0C0;
    int padC4[2];
    std::wstring endScript;
    int speakingLines;
    ECBase::ECDynArray<BindRecord> bindRecords;
    std::vector<unsigned> usedObjectIds;
    Resources unk10C;
    int pad110[(0x124 - 0x110) / 4];
    std::wstring animatic, blendtree, blendtreeName;
    int pad178[(0x190 - 0x178) / 4];
    std::vector<float> skipMarkers;
    ECBase::ECDynArray<std::wstring> soundProjects;
    int pad1B0[2];
    std::vector<Resources> preloads;
    ECBase::ECDynArray<EC::Cutscene::Actor *> actors;
    EC::Cutscene::Actor *cameraActor;
    ECBase::ECDynArray<EC::Cutscene::Curve *> lodCurves;
    int pad1EC[(0x210 - 0x1ec) / 4];
    std::wstring henchmanTag;
    ~CutscenePlayer();
    void UnbindObject(void *);
};
// The free concatenation operator has an LTCG thiscall convention at its call
// sites.
__forceinline std::wstring *Concat(std::wstring *out, const std::wstring &lhs, const wchar_t *rhs)
{
    typedef std::wstring *(__thiscall * Proc)(const std::wstring &, std::wstring *, const wchar_t *);
    return ((Proc)&std::operator+)(lhs, out, rhs);
}
// FUNCTION: 0x007E10A0
CutscenePlayer::~CutscenePlayer()
{
    struct __declspec(align(16))
    {
        Vec4 facing, position;
        Vector3 forward;
        int pad0;
        Vector3 oldFacing;
        int pad1;
        Vector3 pitchFacing;
        int pad2;
        Vector3 oldPosition;
        int pad3;
        Vector3 yawFacing;
        int pad4;
        Quaternion orientation;
        Vector3 finalPos;
        int pad5;
        Vector3 placePosition;
        int pad6;
        Vector3 restoreFacing;
        int pad7;
        Vector3 restorePosition;
        int pad8;
    } vectors;
    struct __declspec(align(16)) VectorResults
    {
        Vec4 rotated;
        Quaternion yaw;
        Vec4 normalized;
        Vec4 facing;
        __forceinline VectorResults()
        {
        }
    };
    const VectorResults &temporaryResults = VectorResults();
    VectorResults &results = const_cast<VectorResults &>(temporaryResults);
    state = 7;
    unsigned i = 0;
    while (i < actors.Size())
    {
        actors[i]->Reset();
        ++i;
    }
    for (i = 0; i < actors.Size(); ++i)
    {
        if (actors[i])
        {
            delete actors[i];
            actors[i] = 0;
        }
    }
    lodCurves.DeleteAll(false);
    unsigned count;
    if (!soundProjects.first)
        count = 0;
    else
        count = (unsigned)(soundProjects.last - soundProjects.first);
    for (i = 0; i < count; ++i)
        SoundManager::Get()->UnloadProject((i < soundProjects.Size()
                                                ? &soundProjects.first[i]
                                                : (std::wstring *)&ECBase::ECDynArray<ECBase::ECString>::s_default),
                                           0);
    if (g_clientExoApp)
    {
        struct
        {
            unsigned index, offset;
            CCCreature *creature;
        } loop;
        loop.index = 0;
        loop.offset = loop.index;
        for (; loop.index < bindRecords.Size(); ++loop.index, loop.offset += sizeof(BindRecord))
        {
            CCObject *object;
            BindRecord &record = loop.index < bindRecords.Size()
                                     ? *(BindRecord *)((char *)bindRecords.first + loop.offset)
                                     : s_emptyBindRecord;
            object = g_clientExoApp->GetObjectById(record.objectId);
            if (object)
            {
                object->notHeldByCutscene = true;
                loop.creature = object->AsCreature();
                CCPlaceable *placeable = object->AsPlaceable();
                if (loop.creature || placeable)
                {
                    if (savedScene)
                    {
                        object->ResetVisualState();
                        object->AddToScene(savedScene);
                    }
                    if (!record.putBack && !placeable)
                    {
                        *(__m128 *)&vectors.position = *(__m128 *)&object->position;
                        *(__m128 *)&vectors.facing = *(__m128 *)&object->orientation;
                        vectors.oldPosition.CopyXYZ(&record.position);
                        if ((char)Vector3::Equals((Vector3 *)&vectors.position, &vectors.oldPosition))
                        {
                            vectors.oldFacing.CopyXYZ(&record.facing);
                            if ((char)Vector3::Equals((Vector3 *)&vectors.facing, &vectors.oldFacing))
                            {
                                vectors.finalPos.CopyXYZ(&record.finalPos);
                                *(__m128 *)&vectors.position =
                                    _mm_add_ps(stagePosition,
                                               *(__m128 *)Quaternion::RotateVector(
                                                   (Vector3 *)&results.rotated, &stageOrientation, &vectors.finalPos));
                                Quaternion::Multiply(&vectors.orientation, stageOrientation, record.finalOri);
                                vectors.forward.x = 0.0f;
                                vectors.forward.y = 1.0f;
                                vectors.forward.z = 0.0f;
                                *(__m128 *)&vectors.facing = *(__m128 *)Quaternion::RotateVector(
                                    (Vector3 *)&results.facing, &vectors.orientation, &vectors.forward);
                                ((Vector3 *)&vectors.facing)->z = 0.0f;
                                *(__m128 *)&vectors.facing = *(__m128 *)Vector3::Normalized(
                                    (Vector3 *)&results.normalized, (Vector3 *)&vectors.facing);
                                object->SetPosition(&vectors.position, true);
                                object->SetOrientation(&vectors.facing);
                                if (loop.creature && loop.creature->Area())
                                {
                                    CCArea *creatureArea = loop.creature->Area();
                                    loop.creature->ReattachAreasOfEffect(&vectors.position, creatureArea->id.Get());
                                }
                                goto restored;
                            }
                        }
                        object->SetPosition(&vectors.position, true);
                    }
                    else
                    {
                        vectors.restorePosition.CopyXYZ(&record.position);
                        object->SetPosition(&vectors.restorePosition, true);
                        vectors.restoreFacing.CopyXYZ(&record.facing);
                        object->SetOrientation(&vectors.restoreFacing);
                    }
                restored:
                    object->SetModelRoom();
                    if (placeable)
                    {
                        vectors.placePosition.CopyXYZ(&record.position);
                        placeable->GetModelObject()->SetPlaceXYZ(&vectors.placePosition);
                        vectors.pitchFacing.CopyXYZ(&record.facing);
                        vectors.yawFacing.CopyXYZ(&record.facing);
                        placeable->GetModelObject()->SetOrientation(
                            Quaternion::FromYawPitchRoll(&results.yaw, Vector3::ToAngle(vectors.yawFacing),
                                                         Vector3::Elevation(&vectors.pitchFacing), 0.0f));
                        placeable->GetModelObject()->AsAnimatable()->Reset();
                        for (std::vector<std::wstring>::iterator it = record.animationTreeNames.begin();
                             it != record.animationTreeNames.finish(); ++it)
                        {
                            Animation::AnimationManager *manager = Animation::AnimationManager::Get();
                            // Build the name in a real local so the compiler owns its
                            // cleanup.
                            std::wstring *actual;
                            Multithreading::SynchSafePointer<Animation::AnimationTree> tree =
                                manager->GetTree(&std::ConcatValue(std::wstring(*it, L".anb", actual), actual));
                            if (tree.target)
                                placeable->GetModelObject()->AsAnimatable()->AddTree(tree);
                        }
                    }
                    UnbindObject(object);
                }
            }
        }
    }
    if (savedScene)
    {
        EclipseGame::Get()->SetCurrentScene(savedScene);
        savedScene = 0;
    }
    if (scene)
    {
        Renderer::LightManagerDefault *manager = scene->GetManager(1);
        manager->useLightSubsets = true;
        manager->MarkLayoutChanged();
    }
    if (unk98)
    {
        EclipseGame::Get()->DestroyScene(scene);
        scene = 0;
    }
    if (area)
    {
        area->ResumeAfterCutscene();
        EC::ChunkManager *manager = area->chunkManager;
        if (manager)
        {
            manager->useViewers = true;
            manager->unk580 = false;
        }
    }
    if (g_clientExoApp)
        g_clientExoApp->guiSystem->Hide(0x21);
    if (g_currentFrameBufferEffects)
        g_currentFrameBufferEffects->dirty = true;
    g_shadowRangeOverrideSq = savedShadowRangeSq;
    g_graphics->ClearCutsceneRunning();
}
