// The original translation unit of the object 0x00A38B50..0x00A39560 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/AnimationPCH.h"
#include "dao_vc8_intrin.h"
#include "Math/MathEpsilon.h"
#include "AnimClip.h"
#include "Math/Vector3f.h"
#include "Gff4/ListReader.h"
#include "Gff4/StructReader.h"

namespace
{
typedef Gff4::StructReader::ListPointer ListPointer;

__forceinline Math::Vector4f ScaleKeyVector(const Math::Vector4f &vector, float scale)
{
    return Math::Vector4f(vector.x * scale, vector.y * scale, vector.z * scale);
}

__forceinline Math::Vector4f AddKeyVectors(const Math::Vector4f &left, const Math::Vector4f &right)
{
    Math::Vector4f sum;
    sum.v = _mm_add_ps(left.v, right.v);
    return sum;
}

__forceinline Vector3 *AsVector3(float *p)
{
    return reinterpret_cast<Vector3 *>(p);
}

} // namespace

__forceinline void *operator new(unsigned int, Math::Vector4f *storage)
{
    return storage;
}

struct __declspec(align(16)) QuatCrossVec
{
    float x, y, z, w;
};

// From src/Core/0x004CB640_Quaternion_Multiply.cpp

// FUNCTION: 0x00A38B50
AnimClip::~AnimClip()
{
}

// FUNCTION: 0x00A38B60
const AnimClip::RotationKey *AnimClip::NextRotationKey(const RotationKey *key)
{
    return key + 1;
}

// FUNCTION: 0x00A38B70
const AnimClip::VectorKey *AnimClip::NextVectorKey(const VectorKey *key)
{
    return key + 1;
}

// From src/Core/0x00A38B80_Quaternion_Negate.cpp
// FUNCTION: 0x00A38B80
Quaternion Quaternion::Negate()
{
    Quaternion q;
    q.x = -x;
    q.y = -y;
    q.z = -z;
    q.w = -w;
    return q;
}

// FUNCTION: 0x00A38BB0
float *AnimClip::CopyRotationKeyValue(float *__restrict out, const RotationKey *key)
{
    out[0] = key->value[0];
    out[1] = key->value[1];
    out[2] = key->value[2];
    out[3] = key->value[3];
    return out;
}

// FUNCTION: 0x00A38BD0
Vector3 *AnimClip::CopyVectorKeyValue(Vector3 *__restrict out, const VectorKey *key)
{
    out->x = key->value[0];
    out->y = key->value[1];
    out->z = key->value[2];
    return out;
}

// FUNCTION: 0x00A38BF0
float *__cdecl AnimClip::InterpolateRotationKeys(float *out, float t0, float t1, float x, float *q0, float *q1)
{
    float t = (x - t0) / (t1 - t0);
    float d = Math::VectorUA4f::Dot4(q0, q1);
    Quaternion *dst = reinterpret_cast<Quaternion *>(out);
    Quaternion *left = reinterpret_cast<Quaternion *>(q0);
    Quaternion *right = reinterpret_cast<Quaternion *>(q1);
    if (d < 0.0f)
    {
        Quaternion::Slerp(dst, left, &right->Negate(), t);
    }
    else
    {
        Quaternion::Slerp(dst, left, right, t);
    }
    return out;
}

// FUNCTION: 0x00A38C60
Math::Vector4f AnimClip::InterpolateVectorKeys(float t0, float t1, float time, const Math::Vector4f &v0,
                                               const Math::Vector4f &v1)
{
    return ScaleKeyVector(AddKeyVectors(ScaleKeyVector(v1, time - t0), ScaleKeyVector(v0, t1 - time)),
                          1.0f / (t1 - t0));
}

// FUNCTION: 0x00A38D20
float *__cdecl AnimClip::SampleRotationKeys(float *out, const RotationKey *keys, unsigned int count, float time)
{
    const RotationKey *prev = keys;
    if (!(time < keys->time) && count != 1)
    {
        const RotationKey *cur = NextRotationKey(keys);
        unsigned int i = 1;
        if (1 < count)
        {
            do
            {
                if (cur->time > time)
                {
                    Math::Float4 local_20;
                    Math::Float4 local_10;
                    CopyRotationKeyValue(&local_20.x, prev);
                    CopyRotationKeyValue(&local_10.x, cur);
                    InterpolateRotationKeys(out, prev->time, cur->time, time, &local_20.x, &local_10.x);
                    return out;
                }
                prev = cur;
                cur = NextRotationKey(cur);
                i++;
            } while (i < count);
        }
    }
    CopyRotationKeyValue(out, prev);
    return out;
}

// FUNCTION: 0x00A38F70
bool AnimClip::GetGobRotation(int timeMs, Quaternion *out)
{
    struct
    {
        union {
            Gff4::TemplateView templateView;
            ListPointer listPointer;
        };
        Gff4::StructReader root;
        Gff4::ListReader list;
        union {
            Gff4::TemplateView trackTemplateView;
            float rotation[4];
        };
    } locals;
    Gff4::StructReader *sr = static_cast<Gff4::StructReader *>(GetRootStructReader(&locals.root));
    void *field = sr->GetTemplateView(&locals.templateView)->FindFieldById(0xfa5);
    sr->ReadList(&locals.list, field);

    unsigned int i = 0;
    for (;;)
    {
        if (i >= (locals.list.first ? *locals.list.first : 0))
            return false;
        locals.root.Gff4::StructReader::StructReader(locals.list.GetStructElement(i));
        locals.listPointer.data = 0;
        field = locals.root.GetTemplateView(&locals.trackTemplateView)->FindFieldById(4000);
        int r = wcscmp((wchar_t *)locals.root.ReadStringPtr(field, &locals.listPointer), L"gob_gobrotation");
        if (r == 0)
        {
            field = locals.root.GetTemplateView(&locals.trackTemplateView)->FindFieldById(0xfa4);
            locals.root.MakeListReader(&locals.listPointer, field);
            const char *base = locals.listPointer.data;
            if (!base)
                return false;
            unsigned int offset = locals.listPointer.offset;
            if (offset != -1 && *ListPointer::HeaderAt(base, offset) != 0)
            {
                _ReadWriteBarrier();
                float t = (float)((double)timeMs / 1000.0);
                float *pf = SampleRotationKeys(locals.rotation, ListPointer::EntriesAt<RotationKey>(base, offset),
                                               *ListPointer::HeaderAt(base, offset) / 5, t);
                out->x = pf[0];
                out->y = pf[1];
                out->z = pf[2];
                out->w = pf[3];
                return true;
            }
            return false;
        }
        i++;
    }
    return false;
}

// FUNCTION: 0x00A390F0
bool AnimClip::GetGobTranslation(int timeMs, Vector3 *out)
{
    Gff4::ListReader tracks;
    {
        Gff4::StructReader rootStorage;
        Gff4::TemplateView rootView;
        Gff4::StructReader *root = static_cast<Gff4::StructReader *>(GetRootStructReader(&rootStorage));
        root->ReadList(&tracks, root->GetTemplateView(&rootView)->FindFieldById(0xfa5));
    }

    for (unsigned int i = 0; i < (tracks.first ? *tracks.first : 0); ++i)
    {
        Gff4::StructReader track(tracks.GetStructElement(i));
        {
            const wchar_t *defaultName = 0;
            Gff4::TemplateView trackView;
            Gff4::Field *nameField = track.GetTemplateView(&trackView)->FindFieldById(0xfa0);
            if (wcscmp(static_cast<const wchar_t *>(track.ReadStringPtr(nameField, &defaultName)),
                       L"gob_gobtranslation") != 0)
                continue;
        }

        ListPointer keys;
        {
            ListPointer listPointer;
            Gff4::TemplateView trackView;
            track.MakeListReader(&listPointer, track.GetTemplateView(&trackView)->FindFieldById(0xfa4));
            if (!listPointer.data || listPointer.offset == ~0u)
                return false;
            if (*ListPointer::HeaderAt(listPointer.data, listPointer.offset) == 0)
                return false;
            keys = listPointer;
        }

        unsigned int count = *ListPointer::HeaderAt(keys.data, keys.offset) / 4;
        {
            Math::Vector4f sample;
            float *result =
                SampleVectorKeys(&sample.x, ListPointer::EntriesAt<VectorKey>(keys.data, keys.offset), count,
                                static_cast<float>(timeMs / 1000.0));
            *reinterpret_cast<__m128 *>(out) = *reinterpret_cast<const __m128 *>(result);
        }
        return true;
    }
    return false;
}

// FUNCTION: 0x00A39260
bool AnimClip::GetRootTranslation(int timeMs, const Math::Vector4f *base, const Quaternion *q, float scale,
                                  Math::Vector4f *out)
{
    bool result = false;
    if ((unsigned char)((Gff4::StructReader *)this)->HasGff4Header())
    {
        __declspec(align(16)) Vector3 zero;
        zero.x = 0.0f;
        zero.y = 0.0f;
        zero.z = 0.0f;
        result = GetGobTranslation(timeMs, &zero);
        // a POD output buffer: a vector with a constructor here schedules the x87
        // product differently
        AxisVector3 rot;
        float *r = (float *)Quaternion::RotateVector(AsVector3(&rot.x), q, &zero);
        Math::Float4 scaled;
        scaled.x = r[0] * scale;
        scaled.y = r[1] * scale;
        scaled.z = r[2] * scale;
        out->v = _mm_add_ps(base->v, *(const __m128 *)&scaled);
    }
    return result;
}

// FUNCTION: 0x00A38DE0
float *__cdecl AnimClip::SampleVectorKeys(float *__restrict out, const VectorKey *keys, unsigned int count, float time)
{
    const VectorKey *cur = keys;
    if (!(time < cur->time) && count != 1)
    {
        const VectorKey *next = NextVectorKey(cur);
        unsigned int i = 1;
        while (i < count)
        {
            if (next->time > time)
            {
                Math::Vector4f a;
                Math::Vector4f b;
                CopyVectorKeyValue(AsVector3(&a.x), cur);
                CopyVectorKeyValue(AsVector3(&b.x), next);
                reinterpret_cast<Math::Vector4f *>(out)->Math::Vector4f::Vector4f(
                    InterpolateVectorKeys(cur->time, next->time, time, a, b));
                return out;
            }
            cur = next;
            next = NextVectorKey(next);
            ++i;
        }
        CopyVectorKeyValue(AsVector3(out), cur);
        return out;
    }
    CopyVectorKeyValue(AsVector3(out), cur);
    return out;
}

// The original callers depend on the registers this out-of-line helper
// preserves.
// FUNCTION: 0x00A38EA0
__declspec(noinline) int Gff4::StructReader::HasGff4Header()
{
    return image != 0 && imageSize > 0x1c && image->words[0] == 0x20464647 && image->words[1] == 0x302e3456;
}

// FUNCTION: 0x00A38ED0
int AnimClip::GetLengthMs()
{
    float local24 = 0.0f;
    Gff4::StructReader local20;
    Gff4::TemplateView local10;
    Gff4::StructReader *reader = static_cast<Gff4::StructReader *>(GetRootStructReader(&local20));
    void *field = reader->GetTemplateView(&local10)->FindFieldById(0xfa9);
    return (int)(reader->ReadFloat(field, &local24) * 1000.0);
}

// FUNCTION: 0x00A38F20
bool AnimClip::HasGobAnim()
{
    unsigned char local_21 = 0;
    Gff4::StructReader local_20;
    Gff4::TemplateView local_10;
    Gff4::StructReader *r = static_cast<Gff4::StructReader *>(GetRootStructReader(&local_20));
    void *field = r->GetTemplateView(&local_10)->FindFieldById(0xfa8);
    unsigned char v = r->ReadByte(field, &local_21);
    return v != 0;
}

// FUNCTION: 0x00A39300
bool AnimClip::GetRootRotation(int timeMs, const Math::Vector4f *base, float scale, Math::Vector4f *out)
{
    bool result = false;
    if ((unsigned char)((Gff4::StructReader *)this)->HasGff4Header())
    {
        Quaternion q;
        q.x = 0.0f;
        q.y = 0.0f;
        q.z = 0.0f;
        q.w = 1.0f;
        result = GetGobRotation(timeMs, &q);
        if (scale != 1.0f)
        {
            float yaw = Quaternion::Yaw(&q) * scale;
            float pitch = Quaternion::Pitch(&q) * scale;
            float roll = Quaternion::Roll(q) * scale;
            q = Quaternion::FromYawPitchRoll(yaw, pitch, roll);
        }
        Quaternion product;
        out->v = *(__m128 *)Quaternion::Multiply(&product, q, reinterpret_cast<const Quaternion &>(*base))
                      ->GetYAxis(reinterpret_cast<Vector3 *>(&Math::Vector4f()));
    }
    return result;
}

// FUNCTION: 0x00A39430
AnimClip::AnimClip(Resources a, unsigned int b)
    : Gff4::ImageView(a.Data(), a.Size()), resource(a), id(b), startTranslation(0.0f, 0.0f, 0.0f),
      endTranslation(0.0f, 0.0f, 0.0f)
{
    GetGobTranslation(0, &startTranslation);
    GetGobTranslation(GetLengthMs(), &endTranslation);
}

// FUNCTION: 0x00A394F0
bool AnimClip::HasGobYaw()
{
    bool result = false;
    int len = GetLengthMs();
    Quaternion q;
    q.x = 0.0f;
    q.y = 0.0f;
    q.z = 0.0f;
    q.w = 1.0f;
    if (GetGobRotation(len, &q))
    {
        float y = (float)fabs(Quaternion::Yaw(&q));
        result = y > 9.999999974752427e-07f;
    }
    return result;
}
