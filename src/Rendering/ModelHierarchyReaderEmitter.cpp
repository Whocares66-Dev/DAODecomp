#include "GraphicsStructures/ModelHierarchyReader.h"
#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"
#include "GraphicsStructures/GraphicsStructuresManager.h"
#include "Gff4/StructReader.h"
#include "Gff4/GenericRef.h"
#include "Math/Float4.h"
#include "Math/Vector4f.h"

#include "ECMemory/Pools.h"
#include "Gff4/ListPtr.h"
#include "Stub.h"
#include <string.h>
#include <intrin.h>
#pragma intrinsic(_ReadBarrier)

extern ECBase::ECString g_emptyString;

template <> void std::vector<unsigned int>::push_back(const unsigned int &);

static __forceinline unsigned char ReadSpawnByte(Gff4::StructReader *reader, unsigned id, const unsigned char &fallback)
{
    Gff4::Field *field = reader->GetTemplateView().FindFieldById(id);
    return reader->ReadByte(field, const_cast<unsigned char *>(&fallback));
}
static __forceinline float ReadSpawnFloat(Gff4::StructReader *reader, unsigned id, const float &fallback)
{
    Gff4::Field *field = reader->GetTemplateView().FindFieldById(id);
    return reader->ReadFloat(field, const_cast<float *>(&fallback));
}
static __forceinline Math::Vector4f ReadSpawnVector(Gff4::StructReader *reader, unsigned id,
                                                    const Math::Vector4f &fallback)
{
    Math::Vector4f value;
    reader->ReadFloatVector3(&value, reader->GetTemplateView().FindFieldById(id), &fallback.x);
    return value;
}

static __forceinline unsigned ReadEmitterDword(Gff4::StructReader *reader, unsigned id, const unsigned &fallback)
{
    Gff4::Field *field = reader->GetTemplateView().FindFieldById(id);
    return reader->ReadDword(field, const_cast<unsigned *>(&fallback));
}

static __forceinline Graphics::IBaseObject *CreateParticleModel(GraphicsStructures::GraphicsStructuresManager *mgr,
                                                                ECBase::ECString &meshName,
                                                                const ECBase::ECString &objectName)
{
    return static_cast<Graphics::IBaseObject *>(
        mgr->CreateObjectDirect(&meshName, const_cast<ECBase::ECString *>(&objectName), Stub::ReturnMaxInt(),
                                ECMemory::GetCurrentPoolId(), -1, -1, 0, &g_emptyString, &g_emptyString, 0));
}

// FUNCTION: 0x00592C60
GraphicsStructures::ObjectNodeBlueprint *GraphicsStructures::ModelHierarchyReader::ReadEmitterBlueprint(
    Gff4::StructReader *structReader)
{
    ECBase::ECDynArray<unsigned> *path;
    {
        unsigned tag = 8;
        path = &fieldIds;
        path->push_back(tag);
    }

    ObjectNodeEmitterBlueprint *bp = new ObjectNodeEmitterBlueprint();
    if (bp == 0)
    {
        return 0;
    }

    bp->name = structReader->ReadWStringById(0x1770, ECBase::ECString());
    bp->materialName = structReader->ReadWStringById(0x1771, ECBase::ECString());
    bp->wsB = structReader->ReadWStringById(0x1772, ECBase::ECString());

    bp->birthrate = ReadSpawnFloat(structReader, 0x177b, 0.0f);
    bp->birthrateRange = ReadSpawnFloat(structReader, 0x177c, 0.0f);
    bp->life = ReadSpawnFloat(structReader, 0x177d, 0.0f);
    bp->lifeRange = ReadSpawnFloat(structReader, 0x177e, 0.0f);
    bp->scaleRange = ReadSpawnFloat(structReader, 0x177f, 0.0f);
    bp->initialSpeed = ReadSpawnFloat(structReader, 0x1780, 0.0f);
    bp->initialSpeedRange = ReadSpawnFloat(structReader, 0x1781, 0.0f);
    bp->acceleration = ReadSpawnFloat(structReader, 0x1782, 0.0f);
    bp->gravityMultiplier = ReadSpawnFloat(structReader, 0x178f, 0.0f);
    bp->unk19C = ReadSpawnFloat(structReader, 0x189b, 0.0f);
    bp->unk1A0 = ReadSpawnFloat(structReader, 0x189c, 0.0f);
    bp->initialRotationSpeed = ReadSpawnFloat(structReader, 0x1783, 0.0f);
    bp->initialRotationSpeedRange = ReadSpawnFloat(structReader, 0x1784, 0.0f);
    bp->rotationalAcceleration = ReadSpawnFloat(structReader, 0x1785, 0.0f);

    bp->worldAxisAcceleration = ReadSpawnVector(structReader, 0x1896, Math::Vector4f(0.0f, 0.0f, 0.0f)).v;
    bp->invMovementSpreadUpdateDelay = ReadSpawnFloat(structReader, 0x1786, 0.0f);
    const double radiansPerDegree = 0.017453279346227646;
    bp->spawnSpreadX = (float)(ReadSpawnFloat(structReader, 0x1787, 0.0f) * radiansPerDegree);
    bp->spawnSpreadY = (float)(ReadSpawnFloat(structReader, 0x1788, 0.0f) * radiansPerDegree);
    bp->movementSpreadX = (float)(ReadSpawnFloat(structReader, 0x1789, 0.0f) * radiansPerDegree);
    bp->movementSpreadY = (float)(ReadSpawnFloat(structReader, 0x178a, 0.0f) * radiansPerDegree);

    bp->wsC = structReader->ReadWStringById(0x1828, ECBase::ECString());
    bp->targetAttraction = ReadSpawnFloat(structReader, 0x1829, 0.0f);
    bp->targetRadius = ReadSpawnFloat(structReader, 0x182a, 0.0f);

    {
        Math::Vector4f def4;
        def4.x = 1.0f;
        def4.y = 1.0f;
        def4.z = 1.0f;
        def4.w = 1.0f;
        Math::Float4 out4;
        const void *color = structReader->ReadVector4ById(&out4, 0x1887, &def4);
        memcpy(&bp->ageMapColorMultiplier, color, sizeof(out4));
    }

    bp->ageMapScaleXMultiplier = ReadSpawnFloat(structReader, 0x1888, 1.0f);
    bp->ageMapScaleYMultiplier = ReadSpawnFloat(structReader, 0x1889, 1.0f);

    bp->b130_2 = ReadSpawnByte(structReader, 0x178c, 0) != 0;
    bp->b130_3 = ReadSpawnByte(structReader, 0x178e, 0) != 0;
    bp->b130_4 = ReadSpawnByte(structReader, 0x1790, 0) != 0;
    bp->b130_5 = ReadSpawnByte(structReader, 0x1791, 0) != 0;
    bp->b131_1 = ReadSpawnByte(structReader, 0x1792, 0) != 0;
    bp->b131_2 = ReadSpawnByte(structReader, 0x1793, 0) != 0;
    bp->b131_3 = ReadSpawnByte(structReader, 0x1794, 0) != 0;
    bp->b131_7 = ReadSpawnByte(structReader, 0x182b, 0) != 0;
    bp->b132_0 = ReadSpawnByte(structReader, 0x182c, 0) != 0;
    bp->b130_0 = ReadSpawnByte(structReader, 0x185f, 0) != 0;
    bp->b130_1 = ReadSpawnByte(structReader, 0x1863, 0) != 0;
    bp->b131_5 = ReadSpawnByte(structReader, 0x189a, 0) != 0;

    bp->unk16C = ReadEmitterDword(structReader, 0x1795, 0);
    bp->unk170 = ReadEmitterDword(structReader, 0x1796, 0);
    bp->i174 = ReadSpawnByte(structReader, 0x185a, 0);

    bp->f2A4 = ReadSpawnFloat(structReader, 0x188a, 0.0f);
    bp->f2A8 = ReadSpawnFloat(structReader, 0x188b, 0.0f);
    bp->unk2B0 = ReadEmitterDword(structReader, 0x18a4, 1);
    bp->f2B4 = ReadSpawnByte(structReader, 0x18a5, 0) != 0;
    bp->i2B8 = ReadSpawnByte(structReader, 0x18b3, 0);

    bp->unk2D0 = ReadSpawnVector(structReader, 0x189e, Math::Vector4f(0.0f, 0.0f, 0.0f)).v;
    bp->unk2E0 = ReadSpawnVector(structReader, 0x189f, Math::Vector4f(0.0f, 0.0f, 0.0f)).v;

    ECBase::ECString meshName = structReader->ReadWStringById(0x188c, ECBase::ECString());
    bp->meshParticleModel = 0;
    if (meshName.size() != 0)
    {
        GraphicsStructuresManager *mgr = GraphicsStructuresManager::Get();
        bp->meshParticleModel = CreateParticleModel(mgr, meshName, L"ChunkyParticle_" + meshName);
    }

    bp->flip.flag0 = ReadSpawnByte(structReader, 0x182d, 0);
    bp->flip.unk4 = ReadSpawnFloat(structReader, 0x1824, 0.0f);
    bp->flip.flag1 = ReadSpawnByte(structReader, 0x1825, 0);
    bp->flip.flag2 = ReadSpawnByte(structReader, 0x1826, 0);
    bp->flip.flag3 = ReadSpawnByte(structReader, 0x1827, 0) != 0;

    if (bp->wsC.size() != 0)
    {
        bp->b131_6 = 1;
    }

    bp->wsD = structReader->ReadWStringById(0x18b5, ECBase::ECString());
    bp->splat.spawnOnContact = ReadSpawnByte(structReader, 0x18b1, 0) != 0;
    bp->b2BC = ReadSpawnByte(structReader, 0x18c4, 0) != 0;

    ObjectNodeBlueprint *child = 0;
    Gff4::ListPtr list;
    structReader->GetListPtrById(&list, 6999);
    unsigned int count = list.Count();
    for (unsigned int i = 0; i < count; ++i)
    {
        const unsigned *offsetWord = list.list + 2 + 2 * i;
        Gff4::StructReader childReader;
        {
            Gff4::GenericRef ref;
            unsigned type = offsetWord[-1];
            unsigned offset = *offsetWord;
            _ReadBarrier();
            ref.block = list.block;
            ref.unkC = static_cast<unsigned short>(type);
            ref.imageSize = list.imageSize;
            ref.a = offset;
            ref.GetStructReader(reinterpret_cast<unsigned *>(&childReader));
        }
        unsigned label = childReader.GetTemplateView().GetLabel();
        switch (label)
        {
        case 0x72747461: // attr
            goto checkChild;
        case 0x616c7073: // spla
            ReadEmitterSplatParams(&childReader, bp);
            break;
        case 0x61746f72: // rota
            ReadNodeRotation(&childReader, bp);
            break;
        case 0x65646f6e: // node
            child = ReadBoneBlueprint(&childReader);
            break;
        case 0x676d656e: // nemg
            child = ReadEmitterGroupBlueprint(&childReader);
            break;
        case 0x67746d65: // emtg
            child = ReadEmitterTargetBlueprint(&childReader);
            break;
        case 0x6868736d: // mshh
            child = ReadMeshBlueprint(&childReader);
            break;
        case 0x6c727477: // wtrl
            child = ReadWeapontrailBlueprint(&childReader);
            break;
        case 0x6c737274: // trsl
            ReadNodeTranslation(&childReader, bp);
            break;
        case 0x6e72746e: // ntrn
            child = ReadTerrainBlueprint(&childReader);
            break;
        case 0x70616d61: // amap
            ReadNodeAgeMaps(&childReader, bp, &bp->unk1D4);
            break;
        case 0x70616e73: // snap
            child = ReadSnaptoPointBlueprint(&childReader);
            break;
        case 0x70727375: // usrp
            child = ReadUsePointBlueprint(&childReader);
            break;
        case 0x72706c6e: // nlpr
            child = ReadLightProbeBlueprint(&childReader);
            break;
        case 0x73616d65: // emas
            ReadEmitterAttachments(&childReader, bp);
            break;
        case 0x746c616e: // nalt
            child = ReadAmbientLightBlueprint(&childReader);
            break;
        case 0x746c636e: // nclt
            child = ReadClothBlueprint(&childReader);
            break;
        case 0x746c706e: // nplt
            child = ReadPointLightBlueprint(&childReader);
            break;
        case 0x746d656e: // nemt
            child = ReadEmitterBlueprint(&childReader);
            break;
        case 0x74727078: // xprt
            ReadExport(&childReader, bp);
            break;
        case 0x74737263: // crst
            child = ReadCrustBlueprint(&childReader);
            break;
        case 0x766e7073: // spnv
            ReadSpawnVolume(&childReader, bp);
            break;
        }
    checkChild:
        if (child != 0)
        {
            bp->children.push_back(child);
            child = 0;
        }
    }

    path->pop_back();
    return bp;
}
