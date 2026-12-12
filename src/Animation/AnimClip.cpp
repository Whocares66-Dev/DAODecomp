// Animation clip sampling and GOB tracks, 0x00A38B50..0x00A39560.

#include "PCH/AnimationPCH.h"
#include "Gff4/FieldIds.h"
#include "AnimClip.h"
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
    return Math::Vector4f(_mm_add_ps(left.v, right.v));
}

} // namespace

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

// FUNCTION: 0x00A38B80
Quaternion Quaternion::Negate()
{
    return Quaternion(-x, -y, -z, -w);
}

// FUNCTION: 0x00A38BB0
Quaternion AnimClip::CopyRotationKeyValue(const RotationKey *key)
{
    return key->value;
}

// FUNCTION: 0x00A38BD0
Math::Vector4f AnimClip::CopyVectorKeyValue(const VectorKey *key)
{
    return Math::Vector4f(key->value.x, key->value.y, key->value.z);
}

// FUNCTION: 0x00A38BF0
Quaternion AnimClip::InterpolateRotationKeys(float t0, float t1, float time, Quaternion &q0, Quaternion &q1)
{
    float t = (time - t0) / (t1 - t0);
    Quaternion result;
    // Choose the shorter arc between the two orientations.
    if (Math::VectorUA4f::Dot4(&q0.x, &q1.x) < 0.0f)
        Quaternion::Slerp(&result, &q0, &q1.Negate(), t);
    else
        Quaternion::Slerp(&result, &q0, &q1, t);
    return result;
}

// FUNCTION: 0x00A38C60
Math::Vector4f AnimClip::InterpolateVectorKeys(float t0, float t1, float time, const Math::Vector4f &v0,
                                               const Math::Vector4f &v1)
{
    return ScaleKeyVector(AddKeyVectors(ScaleKeyVector(v1, time - t0), ScaleKeyVector(v0, t1 - time)),
                          1.0f / (t1 - t0));
}

// FUNCTION: 0x00A38D20
Quaternion AnimClip::SampleRotationKeys(const RotationKey *keys, unsigned int count, float time)
{
    const RotationKey *prev = keys;
    if (time < keys->time || count == 1)
        return CopyRotationKeyValue(keys);

    const RotationKey *cur = NextRotationKey(keys);
    for (unsigned int i = 1; i < count; ++i)
    {
        if (cur->time > time)
        {
            Quaternion a = CopyRotationKeyValue(prev);
            Quaternion b = CopyRotationKeyValue(cur);
            return InterpolateRotationKeys(prev->time, cur->time, time, a, b);
        }
        prev = cur;
        cur = NextRotationKey(cur);
    }
    return CopyRotationKeyValue(prev);
}

// FUNCTION: 0x00A38DE0
Math::Vector4f AnimClip::SampleVectorKeys(const VectorKey *keys, unsigned int count, float time)
{
    const VectorKey *prev = keys;
    if (time < keys->time || count == 1)
        return CopyVectorKeyValue(keys);

    const VectorKey *cur = NextVectorKey(keys);
    for (unsigned int i = 1; i < count; ++i)
    {
        if (cur->time > time)
        {
            Math::Vector4f a = CopyVectorKeyValue(prev);
            Math::Vector4f b = CopyVectorKeyValue(cur);
            return InterpolateVectorKeys(prev->time, cur->time, time, a, b);
        }
        prev = cur;
        cur = NextVectorKey(cur);
    }
    return CopyVectorKeyValue(prev);
}

// The original callers depend on the registers this out-of-line helper
// preserves.
// FUNCTION: 0x00A38EA0
__declspec(noinline) bool Gff4::ImageView::HasGff4Header() const
{
    return IsValid();
}

// FUNCTION: 0x00A38ED0
int AnimClip::GetLengthMs()
{
    float defaultLength = 0.0f;
    Gff4::StructReader storage;
    Gff4::StructReader *root = GetRootStructReader(&storage);
    return static_cast<int>(root->ReadFloat(FindField(*root, Gff4::FieldId::AnimationAnimLength), &defaultLength) *
                            1000.0);
}

// FUNCTION: 0x00A38F20
bool AnimClip::HasGobAnim()
{
    unsigned char defaultValue = 0;
    Gff4::StructReader storage;
    Gff4::StructReader *root = GetRootStructReader(&storage);
    return root->ReadByte(FindField(*root, Gff4::FieldId::AnimationHasGobAnim), &defaultValue) != 0;
}

// FUNCTION: 0x00A38F70
bool AnimClip::GetGobRotation(int timeMs, Quaternion *out)
{
    Gff4::ListReader tracks;
    {
        Gff4::StructReader storage;
        Gff4::StructReader *root = GetRootStructReader(&storage);
        root->ReadList(&tracks, FindField(*root, Gff4::FieldId::AnimationNodeList));
    }
    for (unsigned int i = 0; i < Gff4::ListCount(tracks); ++i)
    {
        Gff4::StructReader track = tracks.GetStructElement(i);
        const wchar_t *defaultName = 0;
        if (wcscmp(track.ReadStringPtr(FindField(track, Gff4::FieldId::AnimationNodeName), &defaultName),
                   L"gob_gobrotation") != 0)
            continue;

        ListPointer list;
        track.MakeListReader(&list, FindField(track, Gff4::FieldId::AnimationNodeData));
        if (!list.data || list.offset == ~0u || *ListPointer::HeaderAt(list.data, list.offset) == 0)
            return false;
        const ListPointer keys = list;
        unsigned int count = *ListPointer::HeaderAt(keys.data, keys.offset) / (sizeof(RotationKey) / sizeof(float));
        *out = SampleRotationKeys(ListPointer::EntriesAt<RotationKey>(keys.data, keys.offset), count, timeMs / 1000.0);
        return true;
    }
    return false;
}

// FUNCTION: 0x00A390F0
bool AnimClip::GetGobTranslation(int timeMs, Math::Vector4f *out)
{
    Gff4::ListReader tracks;
    {
        Gff4::StructReader storage;
        Gff4::StructReader *root = GetRootStructReader(&storage);
        root->ReadList(&tracks, FindField(*root, Gff4::FieldId::AnimationNodeList));
    }
    for (unsigned int i = 0; i < Gff4::ListCount(tracks); ++i)
    {
        Gff4::StructReader track = tracks.GetStructElement(i);
        const wchar_t *defaultName = 0;
        if (wcscmp(track.ReadStringPtr(FindField(track, Gff4::FieldId::AnimationNodeName), &defaultName),
                   L"gob_gobtranslation") != 0)
            continue;

        ListPointer list;
        track.MakeListReader(&list, FindField(track, Gff4::FieldId::AnimationNodeData));
        if (!list.data || list.offset == ~0u || *ListPointer::HeaderAt(list.data, list.offset) == 0)
            return false;
        const ListPointer keys = list;
        unsigned int count = *ListPointer::HeaderAt(keys.data, keys.offset) / (sizeof(VectorKey) / sizeof(float));
        out->v = SampleVectorKeys(ListPointer::EntriesAt<VectorKey>(keys.data, keys.offset), count, timeMs / 1000.0).v;
        return true;
    }
    return false;
}

// FUNCTION: 0x00A39260
bool AnimClip::GetRootTranslation(int timeMs, const Math::Vector4f *base, const Quaternion *q, float scale,
                                  Math::Vector4f *out)
{
    bool result = false;
    if (HasGff4Header())
    {
        Math::Vector4f translation(0.0f, 0.0f, 0.0f);
        result = GetGobTranslation(timeMs, &translation);
        Math::Vector4f rotated;
        const Math::Vector4f *r = Quaternion::RotateVector(&rotated, q, &translation);
        Math::Vector4f scaled = ScaleKeyVector(*r, scale);
        out->v = _mm_add_ps(base->v, scaled.v);
    }
    return result;
}

// FUNCTION: 0x00A39300
bool AnimClip::GetRootRotation(int timeMs, const Quaternion *base, float scale, Math::Vector4f *out)
{
    bool result = false;
    if (HasGff4Header())
    {
        Quaternion q(0.0f, 0.0f, 0.0f, 1.0f);
        result = GetGobRotation(timeMs, &q);
        if (scale != 1.0f)
        {
            float yaw = Quaternion::Yaw(&q) * scale;
            float pitch = Quaternion::Pitch(&q) * scale;
            float roll = Quaternion::Roll(q) * scale;
            q = Quaternion::FromYawPitchRoll(yaw, pitch, roll);
        }
        {
            Quaternion product;
            Math::Vector4f axis;
            // GetYAxis writes xyz. The caller copies the whole aligned vector.
            out->v = Quaternion::Multiply(&product, q, *base)->GetYAxis(&axis)->v;
        }
    }
    return result;
}

// FUNCTION: 0x00A39430
AnimClip::AnimClip(Resources resource, unsigned int id)
    : Gff4::ImageView(resource.Data(), resource.Size()), resource(resource), id(id), startTranslation(0.0f, 0.0f, 0.0f),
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
    Quaternion q(0.0f, 0.0f, 0.0f, 1.0f);
    if (GetGobRotation(len, &q))
    {
        float y = fabs(Quaternion::Yaw(&q));
        result = y > Math::EPSILON;
    }
    return result;
}
