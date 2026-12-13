#include "PCH/WorldPCH.h"

#include "IRoomLayout.h"

#include "Renderer/FrameBufferEffects.h"
#include "GraphicsStructures/SpeedTreeForest.h"
#include "TreeInstance.h"
#include "TreeInstanceArray.h"
#include "IAreaLayout.h"
#include "CRoom.h"
#include "RoomMask.h"
#include "EC/ModelPlacement.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "ECMemory/Pools.h"
#include "Gff4/Field.h"
#include "Gff4/FieldIds.h"
#include "Gff4/ListReader.h"
#include "Gff4/StructReader.h"
#include "Gff4/TemplateView.h"
#include "Math/Vector3f.h"
#include "Math/Vector4f.h"
#include "Quaternion.h"

// FUNCTION: 0x006C5280
float *IRoomLayout::GetLayoutBoundsCenter(float *out)
{
    float *__restrict dst = out;
    dst[0] = layoutBoundsCenter.x;
    dst[1] = layoutBoundsCenter.y;
    dst[2] = layoutBoundsCenter.z;
    return dst;
}

// FUNCTION: 0x00423E70
void *IRoomLayout::GetName()
{
    return &fogColor;
}

// FUNCTION: 0x00A28550
void IRoomLayout::EnsureFrameBufferEffects()
{
    if (frameBufferEffects == 0)
    {
        frameBufferEffects = new Renderer::FrameBufferEffects(3);
    }
}

// FUNCTION: 0x00A285C0
ECBase::ECDynArray<Graphics::IBaseObject *> *IRoomLayout::GetSceneObjectVector()
{
    return &sceneObjects;
}

// FUNCTION: 0x00A285D0
bool CRoom::SeesRoom(CRoom *otherRoom)
{
    if (otherRoom != 0)
        return masks.Intersects(&otherRoom->masks.own[0]);
    return false;
}

// FUNCTION: 0x00A28600
bool __cdecl ECMemory::AllocateSubPools(int a, int b, int *idA, int *idB, void *extra)
{
    *idA = -1;
    *idB = -1;
    return true;
}

// FUNCTION: 0x00A28620
inline TreeInstance::TreeInstance() : orientation(0.0f, 0.0f, 0.0f, 1.0f)
{
}

// The exe's empty destructor is the shared bare ret 0x005BDCF0 (annotated in GFxAction.cpp).
TreeInstance::~TreeInstance()
{
}

TreeInstance TreeInstanceArray::s_default;

// FUNCTION: 0x00A28650
void IRoomLayout::SetBounds(const Math::Vector4f *first, const Math::Vector4f *second)
{
    Math::Vector4f hi;
    hi.x = (first->x > second->x) ? first->x : second->x;
    hi.y = (first->y > second->y) ? first->y : second->y;
    hi.z = (first->z > second->z) ? first->z : second->z;
    Math::Vector4f lo;
    lo.x = (first->x < second->x) ? first->x : second->x;
    lo.y = (first->y < second->y) ? first->y : second->y;
    lo.z = (first->z < second->z) ? first->z : second->z;
    __m128 vhi = hi.v;
    __m128 vlo = lo.v;
    bounds.max.v = vhi;
    _mm_store_ps(&bounds.min.x, vlo);
    Math::Vector4f sum;
    _mm_store_ps(&sum.x, _mm_add_ps(vlo, vhi));
    Math::Vector4f c;
    boundsCenter.v = Vector3::DivideScalar(&c, &sum, 2.0f)->v;
    Math::Vector4f extent;
    extent.v = _mm_sub_ps(vhi, vlo);
    float lenSq = extent.x * extent.x + extent.y * extent.y + extent.z * extent.z;
    boundsRadius = sqrtf(lenSq) * 0.5f;
}

// FUNCTION: 0x00A287A0
TreeInstanceArray::TreeInstanceArray(unsigned int n)
{
    data = 0;
    count = n;
    if (n > 0)
    {
        data = new TreeInstance[n];
    }
}

// FUNCTION: 0x00A28840
void TreeInstanceArray::Clear()
{
    if (data)
    {
        delete[] data;
    }
    data = 0;
    count = 0;
}

// FUNCTION: 0x00A28880
Graphics::IBaseObject *IRoomLayout::GetSceneObject(unsigned int index)
{
    Graphics::IBaseObject *result = 0;
    if (index < GetSceneObjectCount())
        result = sceneObjects[index];
    return result;
}

// FUNCTION: 0x00A288E0
void IRoomLayout::ReadScatterObject(Gff4::StructReader *reader, EC::ModelPlacement *placement)
{
    placement->objectParams.objectId = -1;
    const wchar_t *fallback = 0;
    Gff4::Field *field = reader->GetTemplateView().FindFieldById(Gff4::FieldId::EnvScatterObjPrototype);
    placement->objectParams.name.Assign(reader->ReadStringPtr(field, &fallback));
    placement->position.x = 0.0f;
    placement->position.y = 0.0f;
    placement->position.z = 0.0f;
    placement->orientation = Quaternion(true);
    fallback = 0;
    field = reader->GetTemplateView().FindFieldById(Gff4::FieldId::EnvScatterObjMsiData);
    placement->objectParams.word.Assign(reader->ReadStringPtr(field, &fallback));
    placement->objectParams.pool.Assign(L"-1");
}

// The array's destructor (a 5B tail jump to Clear), called out of line by ~IRoomLayout.
// FUNCTION: 0x00A289B0
TreeInstanceArray::~TreeInstanceArray()
{
    Clear();
}

// FUNCTION: 0x00A289C0
void TreeInstanceArray::Resize(unsigned int n)
{
    if (n > 0)
    {
        TreeInstance *instances = new TreeInstance[n];
        const unsigned int oldCount = count;
        const unsigned int copyCount = n < oldCount ? n : oldCount;
        for (unsigned int i = 0; i < copyCount; ++i)
        {
            instances[i] = data[i];
        }
        if (data)
        {
            delete[] data;
        }
        count = n;
        data = instances;
    }
    else
    {
        Clear();
    }
}

// FUNCTION: 0x00A28B30
unsigned int IRoomLayout::GetSceneObjectCount()
{
    return sceneObjects.InlineSize();
}

// FUNCTION: 0x00A28B50 stdext::_Hash<stdext::_Hmap_traits<ECBase::ECString,Math::VectorUA4f> >::lower_bound

// FUNCTION: 0x00A28D50
void IRoomLayout::ReadTreeInstances(Gff4::StructReader *reader)
{
    Gff4::ListReader list;
    {
        Gff4::TemplateView listTemplate;
        reader->ReadList(&list,
                         reader->GetTemplateView(&listTemplate)->FindFieldById(Gff4::FieldId::EnvRoomTreenodeList));
    }
    unsigned int n = Gff4::ListCount(list);
    if (n != 0 && treeInstances.count == 0)
    {
        TreeInstanceArray *arr = &treeInstances;
        arr->Resize(n);
        if (n > 0)
        {
            unsigned int idDefault = 0;
            unsigned char flagDefault = 0;
            Quaternion rotationDefault(0, 0, 0, 1);
            float scaleDefault = 0.0f;
            const Math::Vector4f tintDefault(1.0f, 1.0f, 1.0f, 1.0f);
            for (unsigned int i = 0; i < n; ++i)
            {
                Gff4::TemplateView idTemplate;
                Gff4::TemplateView positionTemplate;
                Gff4::TemplateView scaleTemplate;
                Gff4::TemplateView tintTemplate;
                Gff4::TemplateView flagsTemplate;
                Gff4::StructReader elem = list.GetStructElement(i);
                TreeInstance &tree =
                    i >= static_cast<unsigned int>(arr->count) ? TreeInstanceArray::s_default : arr->data[i];
                Gff4::Field *idField =
                    elem.GetTemplateView(&idTemplate)->FindFieldById(Gff4::FieldId::EnvAreaTreecontrollerID);
                tree.id = elem.ReadDword(idField, &idDefault);

                Math::Vector4f position;
                elem.ReadFloatVector3(&position,
                                      elem.GetTemplateView(&positionTemplate)->FindFieldById(Gff4::FieldId::Position),
                                      Vector3f().simd.m128_f32);
                tree.position = position.v;

                Quaternion rotation;
                tree.orientation = *elem.ReadFloatVector4ById(&rotation, Gff4::FieldId::Orientation, &rotationDefault);

                Gff4::Field *scaleField =
                    elem.GetTemplateView(&scaleTemplate)->FindFieldById(Gff4::FieldId::EnvTreeScale);
                tree.scale = elem.ReadFloat(scaleField, &scaleDefault);

                Math::Vector4f tint;
                elem.ReadFloatVector4(
                    &tint, elem.GetTemplateView(&tintTemplate)->FindFieldById(Gff4::FieldId::EnvTreeColorTint),
                    &tintDefault.x);
                Math::Color4f color;
                color.r = tint.x;
                color.g = tint.y;
                color.b = tint.z;
                color.a = tint.w;
                tree.tint = color;

                Gff4::Field *flagsField =
                    elem.GetTemplateView(&flagsTemplate)->FindFieldById(Gff4::FieldId::EnvTreeDrawDistance);
                tree.drawDistance = elem.ReadByte(flagsField, &flagDefault);
            }
        }
    }
}

// FUNCTION: 0x00A28FC0
void IRoomLayout::BuildVisibilityMasks(IAreaLayout *layout)
{
    if (layout != 0)
    {
        unsigned int count = visibilityList.InlineSize();
        unsigned int *ids = visibilityList.Begin();
        RoomMask *rb = &masks;
        rb->SetOwn(GetIndex());
        unsigned int i = 0;
        if (count > 0)
        {
            do
            {
                IRoomLayout *room = layout->GetRoomById(ids[i]);
                if (room != 0)
                {
                    Bits4 bits = rb->FromIndex(room->GetIndex());
                    Bits4 *vb = &rb->vis;
                    vb->a = vb->a | bits.a;
                    vb->b = vb->b | bits.b;
                    vb->c = vb->c | bits.c;
                    vb->d = vb->d | bits.d;
                }
                i = i + 1;
            } while (i < count);
        }
    }
    else
    {
        memset(&masks.own, -1, 16);
        memset(&masks.vis, -1, 16);
    }
}

// FUNCTION: 0x00A290E0
IRoomLayout::~IRoomLayout()
{
    if (collisionTreeForest != 0)
    {
        collisionTreeForest->DeleteAllInstances();
        delete collisionTreeForest;
        collisionTreeForest = 0;
    }
    if (plainTreeForest != 0)
    {
        plainTreeForest->DeleteAllInstances();
        delete plainTreeForest;
        plainTreeForest = 0;
    }
    if (frameBufferEffects)
    {
        delete frameBufferEffects;
        frameBufferEffects = 0;
    }
    int *p = &poolIds[2];
    int i = 2;
    do
    {
        ECMemory::FreeSubPool(p[-2]);
        ECMemory::FreeSubPool(*p);
        ++p;
        i = i - 1;
    } while (i != 0);
}

// FUNCTION: 0x00A29220
inline void IRoomLayout::SetSeen(int state, int immediate)
{
    seenState = state;
}

// FUNCTION: 0x00A29230
Graphics::IBaseObject **IRoomLayout::GetSceneObjectsBegin()
{
    if (!sceneObjects.empty())
    {
        return sceneObjects.Begin();
    }
    return 0;
}

// FUNCTION: 0x00A29290 IRoomLayout::`scalar deleting destructor'
// FUNCTION: 0x00A292B0 std::vector<MeshLightmapRecord>::insert
// FUNCTION: 0x00A29360 std::vector<MeshLightmapRecord>::push_back

// The direction with x, y and z negated.
static inline Math::Vector4f NegatedXYZ(const Math::Vector4f *v)
{
    return Math::Vector4f(-v->x, -v->y, -v->z, v->w);
}

// FUNCTION: 0x00A29400
IRoomLayout::IRoomLayout()
    : chunkManager(0), roomId(-1), rotation(0.0f, 0.0f, 0.0f, 0.0f),
      dynShadowDirection(NegatedXYZ(Math::Vector4f::UnitZW())), fogColor(1.0f, 1.0f, 1.0f), fogMaxDistance(500.0f),
      fogMinDistance(0.0f), fogMaxIntensity(0.1f), dynShadowEnabled(1), visibilityList(0), lightVisList(0),
      connectivityList(0), treeForestFlags(0), layoutBoundsCenter(Vector3f::Zero()), collisionTreeForest(0),
      plainTreeForest(0), treeInstances(0), bounds(), frameBufferEffects(0), loadState(3), requestedState(0), unk26C(0),
      rmlLoaded(0),
      // Clear both visibility masks before constructing the scene object list.
      sceneObjects((memset(&masks.vis, 0, sizeof masks.vis), memset(&masks.own, 0, sizeof masks.own), 0)),
      boundsCenter(0.0f, 0.0f, 0.0f), boundsRadius(0.0f), unk2D4(0)
{
    poolIds[0] = -1;
    poolIds[2] = -1;
    poolIds[1] = -1;
    poolIds[3] = -1;
}

// the exe folds this trivial body with Stub::ReturnZeroFloat (0x0083A430)
float IRoomLayout::GetDarknessLevel()
{
    return 0.0f;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void IRoomLayout::SetFadeEnabled(bool)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void IRoomLayout::Show(bool)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void IRoomLayout::UpdateDarkness(float)
{
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void IRoomLayout::NoOp()
{
}

// FUNCTION: 0x00A29690
void EC::ModelPlacement::ReadLightmapAtlases(Gff4::StructReader *reader)
{
    __declspec(align(16)) Gff4::TemplateView view;
    {
        unsigned int defaultId = 0;
        Gff4::Field *idField = reader->GetTemplateView(&view)->FindFieldById(Gff4::FieldId::EnvModelID);
        objectParams.objectId = reader->ReadDword(idField, &defaultId);
    }
    {
        const wchar_t *defaultName = 0;
        Gff4::Field *nameField = reader->GetTemplateView(&view)->FindFieldById(Gff4::FieldId::EnvModelFile);
        objectParams.name.Assign(reader->ReadStringPtr(nameField, &defaultName));
    }
    {
        const wchar_t *defaultPool = 0;
        Gff4::Field *poolField = reader->GetTemplateView(&view)->FindFieldById(Gff4::FieldId::EnvModelInstanceID);
        objectParams.pool.Assign(reader->ReadStringPtr(poolField, &defaultPool));
    }
    objectParams.word.Assign(L"");
    objectParams.groupsMask = 0;
    objectParams.name2.Assign(L"");
    Gff4::ListReader list;
    reader->ReadList(&list, reader->GetTemplateView(&view)->FindFieldById(Gff4::FieldId::EnvModelLightmapAtlasList));
    unsigned int count = Gff4::ListCount(list);
    unsigned int i = 0;
    if (i < count)
    {
        // After the last field lookup, reuse the aligned view storage for the atlas transform.
        Math::Vector4f *transform = new (&view) Math::Vector4f;
        const Math::Vector4f defaultTransform(0.0f, 0.0f, 0.0f, 1.0f);
        const wchar_t *stringDefaults[2] = {0, 0};
        do
        {
            Gff4::StructReader element = list.GetStructElement(i);
            Gff4::TemplateView stringViews[2];
            Gff4::TemplateView transformView;
            Gff4::Field *textureField =
                element.GetTemplateView(&stringViews[0])->FindFieldById(Gff4::FieldId::EnvModelLightmapAtlas);
            ECBase::ECString textureName(element.ReadStringPtr(textureField, &stringDefaults[0]));
            element.ReadFloatVector4(
                transform,
                element.GetTemplateView(&transformView)->FindFieldById(Gff4::FieldId::EnvModelLightmapOffsetScale),
                &defaultTransform.x);
            Math::VectorUA4f offsetScale(&transform->x);
            Gff4::Field *meshField =
                element.GetTemplateView(&stringViews[1])->FindFieldById(Gff4::FieldId::EnvModelLightmapPartID);
            ECBase::ECString meshName(element.ReadStringPtr(meshField, &stringDefaults[1]));
            LightmapAtlas atlas(textureName, &offsetScale, meshName);
            objectParams.meshes.push_back(atlas);
        } while (++i < count);
    }
}

// FUNCTION: 0x00A299B0 stdext::hash_map<ECBase::ECString,Math::VectorUA4f>::operator[]

// FUNCTION: 0x00A29A80
void IRoomLayout::ReadModelPlacement(Gff4::StructReader *reader, EC::ModelPlacement *record)
{
    Gff4::Field *fld;
    Math::Vector4f position;
    {
        const Math::Vector4f defaultPosition(0.0f, 0.0f, 0.0f);
        reader->ReadFloatVector3(&position, reader->GetTemplateView().FindFieldById(Gff4::FieldId::Position),
                                 &defaultPosition.x);
    }
    record->position.simd = position.v;
    const Quaternion defaultRotation(0.0f, 0.0f, 0.0f, 1.0f);
    Quaternion rotation;
    record->orientation = *reader->ReadFloatVector4ById(&rotation, Gff4::FieldId::Orientation, &defaultRotation);

    record->isProp = (record->objectParams.name.size() > 4 &&
                      record->objectParams.name.CheckedSubstring(0u, 4u).EqualsNoCase(L"prp_"))
                         ? 1
                         : 0;

    record->scale = 1.0f;
    fld = reader->GetTemplateView().FindFieldById(Gff4::FieldId::EnvModelScale);
    if (fld != 0)
    {
        float d8 = 0.0f;
        fld = reader->GetTemplateView().FindFieldById(Gff4::FieldId::EnvModelScale);
        record->scale = reader->ReadFloat(fld, &d8);
    }

    fld = reader->GetTemplateView().FindFieldById(Gff4::FieldId::EnvModelDefaultAnimation);
    if (fld != 0)
    {
        const wchar_t *def = 0;
        fld = reader->GetTemplateView().FindFieldById(Gff4::FieldId::EnvModelDefaultAnimation);
        record->defaultAnimation.Assign(reader->ReadStringPtr(fld, &def));
    }

    fld = reader->GetTemplateView().FindFieldById(Gff4::FieldId::EnvModelBlendTreeName);
    if (fld != 0)
    {
        const wchar_t *def = 0;
        fld = reader->GetTemplateView().FindFieldById(Gff4::FieldId::EnvModelBlendTreeName);
        record->blendTreeName.Assign(reader->ReadStringPtr(fld, &def));
    }

    fld = reader->GetTemplateView().FindFieldById(Gff4::FieldId::EnvModelCutAwayOverride);
    if (fld != 0)
    {
        unsigned char d1 = 0;
        fld = reader->GetTemplateView().FindFieldById(Gff4::FieldId::EnvModelCutAwayOverride);
        record->cutAwayOverride = reader->ReadByte(fld, &d1);
    }

    fld = reader->GetTemplateView().FindFieldById(Gff4::FieldId::EnvModelUserParamList);
    Gff4::ListReader list;
    reader->ReadList(&list, fld);
    unsigned int count = Gff4::ListCount(list);

    unsigned int i = 0;
    if (i < count)
    {
        const Math::Vector4f defaults(0.0f, 0.0f, 0.0f, 1.0f);
        const wchar_t *stringDefault = 0;
        do
        {
            Gff4::StructReader elem = list.GetStructElement(i);
            fld = elem.GetTemplateView().FindFieldById(Gff4::FieldId::EnvModelUserParamName);
            const wchar_t *ps = elem.ReadStringPtr(fld, &stringDefault);
            {
                ECBase::ECString key(ps);
                Math::Vector4f value;
                elem.ReadFloatVector4(
                    &value, elem.GetTemplateView().FindFieldById(Gff4::FieldId::EnvModelUserParamValue), &defaults.x);
                Math::VectorUA4f src(&value.x);
                record->overrides.parameters[key] = src;
            }
            ++i;
        } while (i < count);
    }

    record->ReadLightmapAtlases(reader);
}
