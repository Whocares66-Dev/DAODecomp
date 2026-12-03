#include "Gff4/StructReader.h"
#include "Gff4/ListReader.h"
#include "Gff4/Field.h"
#include "CutscenePlayer.h"
#include "CClientExoApp.h"
#include "CCModule.h"
#include "CCArea.h"
#include "EclipseGame.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Renderer/FrameBufferEffects.h"
#include "EC/Cutscene/Curve.h"
#include "Gff4/ImageView.h"
#include "Math/VectorUA4f.h"
#include "Resources.h"

template __declspec(noinline) void std::vector<EC::Cutscene::Curve *>::resize(unsigned int);

extern const unsigned int DAT_00AF0468;
float g_shadowRangeOverrideSq = -1.0f;

using ECBase::ECString;
using Gff4::StructReader;

static __forceinline Gff4::Field *FieldById(StructReader *reader, unsigned id)
{
    return reader->GetTemplateView().FindFieldById(id);
}

static __forceinline const wchar_t *ReadText(StructReader *reader, unsigned id, const wchar_t *fallback)
{
    return static_cast<const wchar_t *>(reader->ReadStringPtr(FieldById(reader, id), &fallback));
}

static __forceinline bool ReadFlag(StructReader *reader, unsigned id, unsigned char value, unsigned char &fallback)
{
    fallback = value;
    return reader->ReadByte(FieldById(reader, id), &fallback) != 0;
}

static __forceinline float ReadReal(StructReader *reader, unsigned id, const float &value)
{
    float fallback = value;
    return reader->ReadFloat(FieldById(reader, id), &fallback);
}

static __forceinline unsigned PreloadCount(const char *data, unsigned offset)
{
    if (data && offset != ~0u)
        return *reinterpret_cast<const unsigned *>(data + offset);
    return 0;
}

static __forceinline Gff4::ListReader ReadList(StructReader *reader, unsigned id)
{
    Gff4::Field *field = FieldById(reader, id);
    if (field)
    {
        int fieldOffset = field->offset;
        int offset = *reinterpret_cast<const int *>(reader->dataPtr + fieldOffset);
        if (offset != -1)
        {
            unsigned type = static_cast<unsigned short>(field->typeWord);
            Gff4::ImageHeader *image = reader->image;
            unsigned size = reader->imageSize;
            unsigned base = reinterpret_cast<unsigned>(image);
            unsigned address = base + image->dataBase + offset;
            return Gff4::ListReader(address, base, size, type);
        }
    }
    return Gff4::ListReader(0, 0, 0, ~0u);
}

static __forceinline Gff4::ListReader ReadCurveList(StructReader *reader, unsigned id)
{
    Gff4::Field *field = FieldById(reader, id);
    if (field)
    {
        int fieldOffset = field->offset;
        int offset = *reinterpret_cast<const int *>(reader->dataPtr + fieldOffset);
        if (offset != -1)
        {
            unsigned type = static_cast<unsigned short>(field->typeWord);
            Gff4::ImageHeader *image = reader->image;
            unsigned size = reader->imageSize;
            unsigned base = reinterpret_cast<unsigned>(image);
            const char *data = reinterpret_cast<const char *>(image) + image->dataBase;
            unsigned address = reinterpret_cast<unsigned>(data + offset);
            return Gff4::ListReader(address, base, size, type);
        }
    }
    return Gff4::ListReader(0, 0, 0, ~0u);
}

static __forceinline Gff4::ListPtr ReadActionList(StructReader *reader, unsigned id)
{
    Gff4::ListPtr result;
    Gff4::Field *field = FieldById(reader, id);
    if (field)
    {
        int fieldOffset = field->offset;
        int offset = *reinterpret_cast<const int *>(reader->dataPtr + fieldOffset);
        if (offset != -1)
        {
            Gff4::ImageHeader *image = reader->image;
            result.imageSize = reader->imageSize;
            result.list = reinterpret_cast<unsigned *>(reinterpret_cast<char *>(image) + image->dataBase + offset);
            result.block = reinterpret_cast<Gff4::Block *>(image);
            return result;
        }
    }
    result.list = 0;
    result.block = 0;
    result.imageSize = 0;
    return result;
}

// FUNCTION: 0x007E1910
void CutscenePlayer::Load(StructReader *reader, bool loadResources)
{
    unsigned char flagDefault;
    warmUp = 0;
    animatic.Assign(ReadText(reader, 0x1390, L""));
    if (!scene)
    {
        if (g_clientExoApp && g_clientExoApp->GetModule())
            area = g_clientExoApp->GetModule()->CurrentArea();
        if (area)
            scene = area->scene;
        if (!scene)
            scene = g_graphics->GetCurrentScene();
        if (ReadFlag(reader, 0x139b, 1, flagDefault))
        {
            if (!scene || !area)
            {
                state = 6;
                return;
            }
        }
        if (area)
            ReadFlag(reader, 0x139b, 1, flagDefault);
    }
    stageResRef.Assign(ReadText(reader, 0x1399, L""));
    {
        float zero = 0.0f;
        runTime = reader->ReadFloat(FieldById(reader, 5000), &zero);
    }
    if (!EclipseGame::Get() || EclipseGame::Get()->captureFrameRate == 0.0f)
    {
        unsigned frameRate = 30;
        fps = static_cast<float>(reader->ReadDword(FieldById(reader, 5016), &frameRate));
    }
    lastFrame = static_cast<int>(fps * runTime);
    endScript.Assign(ReadText(reader, 5001, L""));
    blendtree = reader->ReadWStringById(5007, L"");
    if (blendtree.size() > 4)
        blendtreeName = blendtree.Left(blendtree.size() - 4);

    if (loadResources)
    {
        StructReader::ListPointer list;
        reader->MakeListReader(&list, FieldById(reader, 0x13ec));
        unsigned i = 0;
        char *data = list.data;
        unsigned offset = list.offset + 4;
        for (; i < PreloadCount(data, list.offset); ++i, offset += 4, data = list.data)
        {
            const wchar_t *filename = static_cast<const wchar_t *>(Gff4::ReadStringPtrAt(data, offset));
            Resources handle = Resources::FindNoWait(filename, DAT_00AF0468);
            if (handle.resource)
            {
                preloads.push_back(handle);
            }
            else
            {
                ECString resourceName(filename);
                handle = Resources::FindNoWait(resourceName + L".xml", DAT_00AF0468);
                if (handle.resource)
                    preloads.push_back(handle);
            }
        }
    }

    Gff4::ListReader actorList = ReadList(reader, 0x1450);
    for (unsigned i = 0; i < (actorList.first ? *actorList.first : 0); ++i)
    {
        StructReader actor = actorList.GetStructElement(i);
        if (actor.dataPtr)
            AddActor(&actor);
    }
    {
        Gff4::ListReader curves = ReadCurveList(reader, 0x1393);
        lodCurves.resize(curves.first ? *curves.first : 0);
        for (unsigned i = 0; i < (curves.first ? *curves.first : 0); ++i)
            lodCurves[i] = new EC::Cutscene::Curve(&curves.GetStructElement(i));
    }
    {
        Math::Vector4f origin(0.0f, 0.0f, 0.0f);
        Math::Vector4f position;
        reader->ReadFloatVector3(&position, FieldById(reader, 0x1396), &origin.x);
        lodOriginPos.v = position.v;
        typedef Quaternion (Gff4::StructReader::*ReadQuatUAFn)(unsigned int, const Math::VectorUA4f &);
        lodOriginOri =
            (reader->*reinterpret_cast<ReadQuatUAFn>(
                          static_cast<void *(Gff4::StructReader::*)(void *, unsigned int, void *)>(
                              &Gff4::StructReader::ReadFloatVector4ById)))(0x1397, *Math::VectorUA4f::UnitW());
    }
    henchmanActions = ReadActionList(reader, 0x13bb);
    henchmanTag = reader->ReadWStringById(0x13ba, ECString());
    animSoundEvents = ReadFlag(reader, 0x1394, 1, flagDefault);
    playUntilVoCompletes = ReadFlag(reader, 0x139a, 0, flagDefault);
    if (g_currentFrameBufferEffects)
        g_currentFrameBufferEffects->enabled = ReadFlag(reader, 0x1395, 1, flagDefault);
    savedShadowRangeSq = g_shadowRangeOverrideSq;
    float range = ReadReal(reader, 0x139c, 30.0f);
    if (range > 0.0f)
        g_shadowRangeOverrideSq = range * range;
    lightOcclusion = ReadFlag(reader, 0x139d, 0, flagDefault);
    state = 0;
}
