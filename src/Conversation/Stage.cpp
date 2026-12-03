#include <fvec.h>
#include "Quaternion.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"

#include "Stage.h"
#include "EC/Cutscene/Actor/ActionJumpToCamera.h"
#include "EC/Cutscene/Actor/ActionJumpToPlace.h"
#include "Math/VectorUA4f.h"
#include "Gff4/Field.h"
#include "Gff4/ImageView.h"
#include "Gff4/TemplateView.h"
#include "Gff4/ListReader.h"
#include "dao_vc8_intrin.h"
#include <stddef.h>
#include <xmmintrin.h>
#include "Gff4/StructReader.h"
#include <wchar.h>

static __forceinline Gff4::ListReader GetList(Gff4::StructReader &reader, Gff4::Field *field)
{
    Gff4::ListReader result;
    int offset = 0;
    if (field == 0 || (offset = *(int *)(reader.dataPtr + field->unk08)) == -1)
    {
        result.first = 0;
        result.imageAddress = 0;
        result.imageSize = 0;
        result.elementType = 0xffffffff;
    }
    else
    {
        result.first = (unsigned int *)((char *)reader.image + reader.image->dataBase + offset);
        result.imageAddress = (unsigned int)reader.image;
        result.imageSize = reader.imageSize;
        result.elementType = (field->typeWord >> 16);
    }
    return result;
}

__forceinline Gff4::ListReader GetList(Gff4::StructReader *reader, Gff4::Field *f)
{
    Gff4::ListReader r;
    int iVar1 = 0;
    if (f == 0 || (iVar1 = *(int *)(reader->dataPtr + f->unk08)) == -1)
    {
        r.first = 0;
        r.imageAddress = 0;
        r.imageSize = 0;
        r.elementType = 0xffffffff;
    }
    else
    {
        r.first = (unsigned int *)((char *)reader->image + reader->image->dataBase + iVar1);
        r.imageAddress = (unsigned int)reader->image;
        r.imageSize = reader->imageSize;
        r.elementType = (f->typeWord >> 16);
    }
    return r;
}

__forceinline unsigned int Gff4::ListReader::GetCount()
{
    if (first != 0)
        return *first;
    return 0;
}

// From src/Conversation/0x007D18A0_Stage_GetPlaceCount.cpp
// FUNCTION: 0x007D18A0
unsigned int Stage::GetPlaceCount()
{
    Gff4::StructReader local20;
    Gff4::TemplateView local10;

    Gff4::ImageView *view = (Gff4::ImageView *)this;
    view->GetRootStructReader(&local20);
    Gff4::Field *field = (Gff4::Field *)local20.GetTemplateView(&local10)->FindFieldById(0x2af8);
    Gff4::ListReader list = GetList(local20, field);
    if (list.first != 0)
        return *list.first;
    return 0;
}

// From src/Conversation/0x007D1900_Stage_GetPlaceAt.cpp
// FUNCTION: 0x007D1900
Gff4::StructReader Stage::GetPlaceAt(unsigned int index)
{
    Gff4::StructReader local20;
    Gff4::TemplateView local10;
    Gff4::ListReader local30;
    int iVar1 = 0;

    Gff4::ImageView *view = (Gff4::ImageView *)this;
    view->GetRootStructReader(&local20);
    void *field = ((Gff4::TemplateView *)local20.GetTemplateView(&local10))->FindFieldById(0x2af8);
    if (field == 0 || (iVar1 = *(int *)(local20.dataPtr + ((Gff4::Field *)field)->unk08)) == -1)
    {
        local30.listAddress = 0;
        local30.imageAddress = 0;
        local30.imageSize = 0;
        local30.elementType = 0xffffffff;
    }
    else
    {
        unsigned int flags = (unsigned short)((Gff4::Field *)field)->typeWord;
        Gff4::ImageHeader *img = local20.image;
        int p = (int)img + img->dataBase;
        p += iVar1;
        local30.listAddress = p;
        local30.imageAddress = (unsigned int)img;
        local30.imageSize = local20.imageSize;
        local30.elementType = flags;
    }
    return local30.GetStructElement(index);
}

// From src/Conversation/0x007D19A0_Stage_FindPlaceByTag.cpp
// FUNCTION: 0x007D19A0
void Stage::FindPlaceByTag(void *out, const wchar_t *tag)
{
    struct
    {
        Gff4::ListReader list;
        Gff4::StructReader reader;
        int tmp[4];
    } locals;

    Gff4::ImageView *view = (Gff4::ImageView *)this;
    view->GetRootStructReader(&locals.reader);
    void *field =
        reinterpret_cast<Gff4::TemplateView *>(locals.reader.GetTemplateView(locals.tmp))->FindFieldById(0x2af8);
    int iVar1 = 0;
    if (field == 0 || (iVar1 = *(int *)(locals.reader.dataPtr + ((Gff4::Field *)field)->unk08)) == -1)
    {
        locals.list.listAddress = 0;
        locals.list.imageAddress = 0;
        locals.list.imageSize = 0;
        locals.list.elementType = 0xffffffff;
    }
    else
    {
        unsigned int flags = (unsigned short)((Gff4::Field *)field)->typeWord;
        Gff4::ImageHeader *img = locals.reader.image;
        int p = (int)img + img->dataBase;
        p += iVar1;
        locals.list.listAddress = p;
        locals.list.imageAddress = (unsigned int)img;
        locals.list.imageSize = locals.reader.imageSize;
        locals.list.elementType = flags;
    }
    unsigned int count = locals.list.listAddress ? *(unsigned int *)locals.list.listAddress : 0;

    unsigned int i = 0;
    if (count > 0)
    {
        void *def = "";
        do
        {
            (locals.list.*reinterpret_cast<void (Gff4::ListReader::*)(void *, unsigned int)>(
                              &Gff4::ListReader::GetStructElement))(&locals.reader, i);
            void *f1 =
                reinterpret_cast<Gff4::TemplateView *>(locals.reader.GetTemplateView(locals.tmp))->FindFieldById(1);
            const wchar_t *pa = (const wchar_t *)locals.reader.ReadStringPtr(f1, &def);
            if (wcscmp(pa, tag) == 0)
            {
                *(Gff4::StructReader *)out = locals.reader;
                return;
            }
            i = i + 1;
        } while (i < count);
    }
    Gff4::StructReader *result = (Gff4::StructReader *)out;
    result->image = 0;
    result->imageSize = 0;
    result->dataPtr = 0;
}

// From src/Conversation/0x007D1AF0_Stage_GetCameraCount.cpp
// FUNCTION: 0x007D1AF0
unsigned int Stage::GetCameraCount()
{
    Gff4::StructReader local20;
    Gff4::TemplateView local10;

    Gff4::ImageView *view = (Gff4::ImageView *)this;
    view->GetRootStructReader(&local20);
    Gff4::Field *field =
        (Gff4::Field *)reinterpret_cast<Gff4::TemplateView *>(local20.GetTemplateView(&local10))->FindFieldById(0x2af9);
    Gff4::ListReader list = GetList(&local20, field);
    return list.GetCount();
}

// From src/Conversation/0x007D1B50_Stage_GetCameraAt.cpp
// FUNCTION: 0x007D1B50
Gff4::StructReader Stage::GetCameraAt(unsigned int index)
{
    Gff4::StructReader local20;
    Gff4::TemplateView local10;
    Gff4::ListReader local30;
    int iVar1 = 0;

    Gff4::ImageView *view = (Gff4::ImageView *)this;
    view->GetRootStructReader(&local20);
    void *field = ((Gff4::TemplateView *)local20.GetTemplateView(&local10))->FindFieldById(0x2af9);
    if (field == 0 || (iVar1 = *(int *)(local20.dataPtr + ((Gff4::Field *)field)->unk08)) == -1)
    {
        local30.listAddress = 0;
        local30.imageAddress = 0;
        local30.imageSize = 0;
        local30.elementType = 0xffffffff;
    }
    else
    {
        unsigned int flags = (unsigned short)((Gff4::Field *)field)->typeWord;
        Gff4::ImageHeader *img = local20.image;
        int p = (int)img + img->dataBase;
        p += iVar1;
        local30.listAddress = p;
        local30.imageAddress = (unsigned int)img;
        local30.imageSize = local20.imageSize;
        local30.elementType = flags;
    }
    return local30.GetStructElement(index);
}

// From src/Conversation/0x007D1BF0_Stage_FindCameraByTag.cpp
// FUNCTION: 0x007D1BF0
void Stage::FindCameraByTag(void *out, const wchar_t *tag)
{
    struct Locals
    {
        Gff4::ListReader local30;
        Gff4::StructReader local20;
        int local10[4];
    } locals;
    unsigned int count;
    unsigned int idx;

    Gff4::ImageView *view = (Gff4::ImageView *)this;
    view->GetRootStructReader(&locals.local20);
    void *field =
        reinterpret_cast<Gff4::TemplateView *>(locals.local20.GetTemplateView(locals.local10))->FindFieldById(0x2af9);
    int off = 0;
    if (field == 0 || (off = *(int *)(locals.local20.dataPtr + ((Gff4::Field *)field)->unk08)) == -1)
    {
        locals.local30.listAddress = 0;
        locals.local30.imageAddress = 0;
        locals.local30.imageSize = 0;
        locals.local30.elementType = 0xffffffff;
    }
    else
    {
        unsigned int flags = (unsigned short)((Gff4::Field *)field)->typeWord;
        Gff4::ImageHeader *img = locals.local20.image;
        int p = (int)img + img->dataBase;
        p += off;
        locals.local30.listAddress = p;
        locals.local30.imageAddress = (unsigned int)img;
        locals.local30.imageSize = locals.local20.imageSize;
        locals.local30.elementType = flags;
    }
    count = locals.local30.listAddress ? *(unsigned int *)locals.local30.listAddress : 0;
    idx = 0;
    if (idx < count)
    {
        void *def = "";
        do
        {
            (locals.local30.*reinterpret_cast<void (Gff4::ListReader::*)(void *, unsigned int)>(
                                 &Gff4::ListReader::GetStructElement))(&locals.local20, idx);
            void *fld = reinterpret_cast<Gff4::TemplateView *>(locals.local20.GetTemplateView(locals.local10))
                            ->FindFieldById(1);
            const wchar_t *a = (const wchar_t *)locals.local20.ReadStringPtr(fld, &def);
            int r = wcscmp(a, tag);
            if (r == 0)
            {
                *(Gff4::StructReader *)out = locals.local20;
                return;
            }
            ++idx;
        } while (idx < count);
    }
    unsigned int *o = (unsigned int *)out;
    o[0] = 0;
    o[1] = 0;
    o[3] = 0;
}

// From src/Conversation/0x007D1D40_Stage_GetPlacePose.cpp
// FUNCTION: 0x007D1D40
char Stage::GetPlacePose(void *tag, float *position, float *orientation)
{
    Gff4::StructReader local;
    int tmp[4];
    Math::Vector4f def;
    Math::Vector4f outv;
    FindPlaceByTag(&local, static_cast<const ECBase::ECString *>(tag)->c_str());
    if (local.dataPtr != 0)
    {
        def.x = 0.0f;
        def.y = 0.0f;
        def.z = 0.0f;
        local.ReadFloatVector3(&outv, ((Gff4::TemplateView *)local.GetTemplateView(tmp))->FindFieldById(4), &def.x);
        def.x = 0.0f;
        def.y = 0.0f;
        def.z = 0.0f;
        def.w = 1.0f;
        *(__m128 *)position = *(__m128 *)&outv;
        float *p = (float *)local.ReadFloatVector4ById(tmp, 5, &def);
        orientation[0] = p[0];
        orientation[1] = p[1];
        orientation[2] = p[2];
        orientation[3] = p[3];
        return 1;
    }
    return 0;
}

// FUNCTION: 0x007D1E10
void *Stage::GetPlaceDefaultCamera(void *out, void *placeTag)
{
    volatile int zero = 0;
    Gff4::StructReader local;
    Gff4::TemplateView tmp;
    FindPlaceByTag(&local, static_cast<const ECBase::ECString *>(placeTag)->c_str());
    if (local.dataPtr != 0)
    {
        placeTag = (void *)"";
        void *field = ((Gff4::TemplateView *)local.GetTemplateView(&tmp))->FindFieldById(0x2afc);
        const wchar_t *s = (const wchar_t *)local.ReadStringPtr(field, &placeTag);
        static_cast<ECBase::ECString *>(out)->ECBase::ECString::ECString(s);
        return out;
    }
    static_cast<ECBase::ECString *>(out)->ECBase::ECString::ECString(L"");
    return out;
}

#include "ECBase/ECDynArray.h"
static __forceinline float CameraFloat(Gff4::StructReader &camera, unsigned id, const float &fallback)
{
    Gff4::Field *field = camera.GetTemplateView().FindFieldById(id);
    return camera.ReadFloat(field, const_cast<float *>(&fallback));
}

static __forceinline unsigned char CameraByte(Gff4::StructReader &camera, unsigned id, const unsigned char &fallback)
{
    Gff4::Field *field = camera.GetTemplateView().FindFieldById(id);
    return camera.ReadByte(field, const_cast<unsigned char *>(&fallback));
}

// FUNCTION: 0x007D1EA0
bool Stage::GetCameraPose(const ECBase::ECString &tag, Math::Vector4f &position, Quaternion &orientation, float &fov,
                          ECBase::ECString &firstTag, ECBase::ECString &secondTag,
                          ECBase::ECDynArray<ECBase::ECString> &lookList, unsigned &lookType)
{
    Gff4::StructReader camera;
    FindCameraByTag(&camera, tag.c_str());
    if (camera.dataPtr)
    {
        Math::Vector4f fallback;
        {
            fallback.x = 0.0f;
            fallback.y = 0.0f;
            fallback.z = 0.0f;
            Math::Vector4f value;
            camera.ReadFloatVector3(&value, camera.GetTemplateView().FindFieldById(4), &fallback.x);
            position.v = value.v;
            fallback.x = 0.0f;
            fallback.y = 0.0f;
            fallback.z = 0.0f;
            fallback.w = 1.0f;
            orientation = camera.ReadFloatVector4ById(5, fallback);
        }
        fov = CameraFloat(camera, 0x2afb, 0.0f);
        lookType = CameraByte(camera, 0x2b01, 0);
        firstTag = camera.ReadWStringById(0x2afe, ECBase::ECString());
        secondTag = camera.ReadWStringById(0x2aff, ECBase::ECString());
        ECBase::ECString names = camera.ReadWStringById(0x2b00, ECBase::ECString());
        names.Split(L" ", &lookList);
        return true;
    }
    return false;
}

// Merged from src/Conversation/ActionJumpToCamera.cpp (SAMEUNIT with Stage::GetCameraPose
// so VC8 escape analysis proves &lookType never escapes in PlaceStageCamera 0x007DEAF0).

// FUNCTION: 0x007DC450
EC::Cutscene::Actor::ActionJumpToCamera::ActionJumpToCamera(void *reader, void *actor)
    : EC::Cutscene::Actor::Action((Gff4::StructReader *)reader, (EC::Cutscene::Actor *)actor)
{
    position.x = 0.0f;
    position.y = 0.0f;
    position.z = 0.0f;
    orientation.x = 0.0f;
    orientation.y = 0.0f;
    orientation.z = 0.0f;
    orientation.w = 1.0f;
    actor = "";
    Gff4::StructReader *r = (Gff4::StructReader *)reader;
    Gff4::TemplateView buf;
    void *fld = ((Gff4::TemplateView *)r->GetTemplateView(&buf))->FindFieldById(1);
    wchar_t *s = (wchar_t *)r->ReadStringPtr(fld, &actor);
    name.Assign(s);
    *(unsigned char *)&actor = 0;
    fld = ((Gff4::TemplateView *)r->GetTemplateView(&buf))->FindFieldById(0x15c2);
    unsigned char b = r->ReadByte(fld, (unsigned char *)&actor);
    flag44 = b != 0;
    *(unsigned char *)&actor = 0;
    fld = ((Gff4::TemplateView *)r->GetTemplateView(&buf))->FindFieldById(0x15c3);
    b = r->ReadByte(fld, (unsigned char *)&actor);
    flag45 = b != 0;
    fov = 60.0f;
    flag46 = 0;
}

// FUNCTION: 0x007DD050 EC::Cutscene::Actor::ActionJumpToCamera::~ActionJumpToCamera
void EmitActionJumpToCameraDestructor(EC::Cutscene::Actor::ActionJumpToCamera *action)
{
    action->EC::Cutscene::Actor::ActionJumpToCamera::~ActionJumpToCamera();
}

// FUNCTION: 0x007DE060
void EC::Cutscene::Actor::ActionJumpToCamera::ApplyLookAtHeight(ECBase::ECString &primaryPlace,
                                                                ECBase::ECDynArray<ECBase::ECString> &secondaryPlaces,
                                                                int *lookingAtType)
{
    float total = 0.0f;
    unsigned int count = 0;
    Actor *primaryActor = actor->player->FindActorJumpedToPlaceAt(primaryPlace, start);
    if (primaryActor != 0)
    {
        total = (float)((double)this->GetGroundDelta(&primaryPlace) + 0.0);
        if (*lookingAtType == 1)
        {
            total = (float)((double)primaryActor->GetHeight() - 1.75 + total);
        }
        count = 1;
    }
    for (unsigned i = 0; i < secondaryPlaces.size(); ++i)
    {
        ActionJumpToCamera *action = this;
        Actor *found = action->actor->player->FindActorJumpedToPlaceAt(secondaryPlaces[i], action->start);
        if (found != 0)
        {
            total = action->GetGroundDelta(&secondaryPlaces[i]) + total;
            if (*lookingAtType == 1)
            {
                total = (float)((double)found->GetHeight() - 1.75 + total);
            }
            count = count + 1;
        }
    }
    float avg = total;
    if (count > 0)
    {
        avg = total / (float)(unsigned int)count;
    }
    __m128 current = *(__m128 *)&position;
    __declspec(align(16)) Math::Vector4f delta;
    delta.x = 0.0f;
    delta.y = 0.0f;
    delta.z = avg;
    *(__m128 *)&position = _mm_add_ps(current, *(__m128 *)&delta);
}

// FUNCTION: 0x007DE220
void EC::Cutscene::Actor::ActionJumpToCamera::ApplyLookAtPitch(ECBase::ECString &placeA, ECBase::ECString &placeB,
                                                               ECBase::ECDynArray<ECBase::ECString> &secondaryPlaces)
{
    Actor *target = actor->player->FindActorJumpedToPlaceAt(placeB, start);
    Actor *source = actor->player->FindActorJumpedToPlaceAt(placeA, start);
    if (target && source)
    {
        float sourceHeight = source->GetHeight();
        float targetHeight = target->GetHeight();
        float sourceGround = GetGroundDelta(&placeA);
        float targetGround = GetGroundDelta(&placeB);

        Math::Vector4f sourceWorld;
        __m128 targetWorld;
        struct
        {
            Quaternion temp;
            Math::Vector4f targetPlace;
            Quaternion pitch;
            Math::Vector4f sourcePlace;
        } work;
        actor->GetStagePlacePosition(&work.targetPlace, &placeB);
        actor->GetStagePlacePosition(&work.sourcePlace, &placeA);

        CutscenePlayer *p = actor->player;
        {
            Math::Vector4f sum;
            F32vec4 rotated(*reinterpret_cast<__m128 *>(Quaternion::RotateVector(
                &Vector3(), &p->stageOrientation, reinterpret_cast<Vector3 *>(&work.targetPlace))));
            __m128 offset = p->stagePosition.v;
            _ReadBarrier();
            p = actor->player;
            _mm_store_ps(&sum.x, _mm_add_ps(rotated, offset));
            targetWorld = sum.v;
        }
        sourceWorld.v =
            _mm_add_ps(p->stagePosition.v, *reinterpret_cast<__m128 *>(Quaternion::RotateVector(
                                               reinterpret_cast<Vector3 *>(&sourceWorld), &p->stageOrientation,
                                               reinterpret_cast<Vector3 *>(&work.sourcePlace))));

        float dz = position.z - sourceWorld.z;
        {
            Math::Vector4f toTarget;
            toTarget.v = _mm_sub_ps(targetWorld, _mm_load_ps(&position.x));
            float ratio;
            if (flag45)
                ratio = static_cast<float>(sourceHeight / 1.75);
            else
                ratio = static_cast<float>(sourceHeight / 1.75);
            float product = dz * ratio;
            float diff = product - dz;
            if (flag44)
                dz = diff + sourceGround;
            else
                dz = diff + sourceGround;
            Vector3::ProjectOnto(reinterpret_cast<Vector3 *>(&sourceWorld), reinterpret_cast<Vector3 *>(&toTarget),
                                 orientation.GetYAxis(reinterpret_cast<Vector3 *>(&work.temp)));
        }
        double delta = static_cast<float>(targetHeight - 1.75 + targetGround) - static_cast<double>(dz);
        float zero = 0;
        float sum = sourceWorld.x * sourceWorld.x + sourceWorld.y * sourceWorld.y + zero * zero;
        float distance = sqrtf(sum);
        double angle = atan(static_cast<double>(static_cast<float>(delta / distance)));
        work.pitch.FromAxisAngle(
            reinterpret_cast<float *>(orientation.GetXAxis(reinterpret_cast<Vector3 *>(&work.temp))), angle);
        position.z += dz;
        orientation = *Quaternion::Multiply(&work.temp, work.pitch, orientation);
    }
}

// FUNCTION: 0x007DEAF0
void EC::Cutscene::Actor::ActionJumpToCamera::PlaceStageCamera()
{
    ECBase::ECString firstTag;
    ECBase::ECString secondTag;
    ECBase::ECDynArray<ECBase::ECString> lookTargets(0);
    unsigned int lookType = 0;

    if (reinterpret_cast<Stage *>(&actor->player->stageData)
            ->GetCameraPose(name, position, orientation, fov, firstTag, secondTag, lookTargets, lookType))
    {
        CutscenePlayer *player = actor->player;
        const Math::Vector4f &translation = player->stagePosition;
        {
            Math::Vector4f rotated;
            Vector3 *result = Quaternion::RotateVector(reinterpret_cast<Vector3 *>(&rotated), &player->stageOrientation,
                                                       reinterpret_cast<const Vector3 *>(&position));
            position.v = _mm_add_ps(translation.v, *reinterpret_cast<const __m128 *>(result));
        }
        _ReadWriteBarrier();
        {
            Quaternion result;
            orientation = *Quaternion::Multiply(&result, actor->player->stageOrientation, orientation);
        }
        if (lookType == 2)
            ApplyLookAtPitch(firstTag, secondTag, lookTargets);
        else if (lookType == 1 || lookType == 3)
            ApplyLookAtHeight(secondTag, lookTargets, reinterpret_cast<int *>(&lookType));
    }
}

// FUNCTION: 0x007DC720
void EC::Cutscene::Actor::ActionJumpToPlace::Update(float dt, float tLocal)
{
    if (!field_0x60)
    {
        CutscenePlayer *player = actor->player;
        _ReadBarrier();
        Stage &stage = *reinterpret_cast<Stage *>(&player->stageData);
        if (reinterpret_cast<const Gff4::ImageView &>(stage).IsValid())
        {
            Math::Vector4f &position = *reinterpret_cast<Math::Vector4f *>(field_0x70);
            Quaternion &orientation = *reinterpret_cast<Quaternion *>(field_0x80);
            Math::Vector4f direction;
            __declspec(align(16)) Quaternion rotation;
            if (stage.GetPlacePose(&field_0x28, &position.x, &orientation.x) && !field_0x44.empty())
            {
                bool gotTarget = false;
                {
                    Math::Vector4f target(0.0f, 0.0f, 0.0f);
                    if (reinterpret_cast<Stage *>(&actor->player->stageData)
                            ->GetPlacePose(&field_0x44, &target.x, &direction.x))
                    {
                        direction.v = _mm_sub_ps(target.v, position.v);
                        gotTarget = true;
                    }
                }
                if (gotTarget)
                {
                    Math::Vector4f axis(0.0f, 0.0f, 1.0f);
                    const float angle = static_cast<float>(Vector3::ToAngle(direction) * 0.017453279346227646);
                    Quaternion *facing = rotation.FromAxisAngle(&axis.x, angle);
                    reinterpret_cast<Math::VectorUA4f *>(&orientation)
                        ->Math::VectorUA4f::VectorUA4f(*reinterpret_cast<const Math::VectorUA4f *>(facing));
                }
            }

            CutscenePlayer *current = actor->player;
            Vector3 *rotated =
                Quaternion::RotateVector(reinterpret_cast<Vector3 *>(&rotation), &current->stageOrientation,
                                         reinterpret_cast<const Vector3 *>(&position));
            position.v = _mm_add_ps(_mm_load_ps(&rotated->x), current->stagePosition.v);
            actor->SnapToWalkmesh(&position.x);
        }
        field_0x60 = 1;
    }
    actor->SetModelPlace(reinterpret_cast<Math::Vector4f *>(field_0x70), true);
    actor->SetStageLocalOrientation(*reinterpret_cast<const Quaternion *>(field_0x80), true);
}

#include <intrin.h>

static __forceinline void InitStageCamera(EC::Cutscene::Actor::ActionJumpToCamera *self)
{
    EC::Cutscene::Actor *owner = self->actor;
    CutscenePlayer *player = owner->player;
    _ReadBarrier();
    const Gff4::ImageHeader *header = static_cast<const Gff4::ImageHeader *>(player->stageData);
    if (!header || player->stageSize <= sizeof(Gff4::ImageHeader) || header->words[0] != 0x20464647)
        return;
    if (self->firstFrame)
    {
        if (header->words[1] != 0x302e3456)
            return;
    }
    else if (header->words[1] != 0x302e3456)
    {
        return;
    }

    if (self->flag45)
    {
        EC::Cutscene::Actor *henchman = player->henchmanActor;
        if (henchman)
        {
            ECBase::ECDynArray<EC::Cutscene::Actor::Action *> &actions = henchman->actions;
            for (unsigned index = 0; index < actions.size(); ++index)
            {
                if (actions[index]->type == 0x19)
                {
                    EC::Cutscene::Actor::Action *action =
                        *static_cast<EC::Cutscene::Actor::Action **>(actions.At(index));
                    const ECBase::ECString &place =
                        static_cast<EC::Cutscene::Actor::ActionJumpToPlace *>(action)->field_0x28;
                    self->name =
                        reinterpret_cast<Stage *>(&self->actor->player->stageData)->GetPlaceDefaultCamera(place);
                    break;
                }
            }
        }
        else
        {
            self->name.Assign(L"");
        }
    }
    else if (self->flag44)
    {
        self->name = reinterpret_cast<Stage *>(&owner->player->stageData)->GetPlaceDefaultCamera(self->name);
    }
    self->PlaceStageCamera();
}

// FUNCTION: 0x007DF2F0
void EC::Cutscene::Actor::ActionJumpToCamera::Update(float dt, float tLocal)
{
    if (!flag46)
    {
        InitStageCamera(this);
        flag46 = true;
    }

    actor->SetModelPlace(&position, true);
    actor->SetOrientation(orientation, true);
    actor->fov = fov;
}

// Globals the exe builds at start-up, named by address; no code of ours reads them yet.
// A line marked "unit not proven" is placed only by its tu_map object range.
ECBase::ECString DAT_00c4c158(L"<chest>");
ECBase::ECString DAT_00c4c174(L"GlovesM1");
ECBase::ECString DAT_00c4c190(L"BootsM1");
ECBase::ECString DAT_00c4c1ac(L"<main_weapon>");
ECBase::ECString DAT_00c4c1c8(L"<offhand_weapon>");
ECBase::ECString DAT_00c4c1e4(L"HelmetM1");
ECBase::ECString DAT_00c4c200(L"CloakM1");
