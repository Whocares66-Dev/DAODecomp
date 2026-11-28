#include "GraphicsStructures/XMLToGff4Converter.h"
#include "GraphicsStructures/StreamData.h"
#include "XML_Document_Node.h"
#include "Gff4/Template.h"
#include "Gff4/TemplateView.h"
#include "Math/Vector4f.h"
#include "Math/Vector3f.h"
#include "WideStringStream.h"
#include <intrin.h>

#pragma intrinsic(_ReadWriteBarrier)

extern ECBase::ECString g_emptyString;
extern float g_jointLimitInfinity;

// These vector members are called out of line in the executable.
template <> unsigned int &std::vector<unsigned int>::back();
template <> void std::vector<unsigned int>::push_back(const unsigned int &);

static __forceinline void AddTemplateField(Gff4::Template &t, unsigned int id, unsigned int type)
{
    t.AddField(id, Gff4::FieldType(type));
}

static __forceinline ECBase::ECString &GetAttr(XML_Document_Node *n, const ECBase::ECString &name,
                                               const ECBase::ECString &def)
{
    return n->GetAttribute(name, const_cast<ECBase::ECString &>(def));
}

// FUNCTION: 0x0057A550
GraphicsStructures::XMLToGff4Converter::~XMLToGff4Converter()
{
}

// FUNCTION: 0x00599E80
int GraphicsStructures::XMLToGff4Converter::GetCurrentNodeType()
{
    return nodeStack.back();
}

// FUNCTION: 0x00599F00
void GraphicsStructures::XMLToGff4Converter::PopNodeType()
{
    nodeStack.pop_back();
}

// FUNCTION: 0x0059BB60
void GraphicsStructures::XMLToGff4Converter::ReadXMLJointPulley(XML_Document_Node *node, Gff4::FlatRef *ref)
{
    ECBase::ECString text;
    text = node->GetAttribute(L"Distance", g_emptyString);
    float distance = text.empty() ? 0.0f : text.WideToFloat();

    text = node->GetAttribute(L"Pulley1", g_emptyString);
    Vector3f pulley1;
    if (text.empty())
        pulley1.simd = Vector3f::Zero().simd;
    else
        ParseVector3Text(text, &pulley1.x);

    text = node->GetAttribute(L"Pulley2", g_emptyString);
    Vector3f pulley2;
    if (text.empty())
        pulley2.simd = Vector3f::Zero().simd;
    else
        ParseVector3Text(text, &pulley2.x);

    text = node->GetAttribute(L"Ratio", g_emptyString);
    float ratio = text.empty() ? 1.0f : text.WideToFloat();
    text = node->GetAttribute(L"Stiffness", g_emptyString);
    float stiffness = text.empty() ? 1.0f : text.WideToFloat();

    unsigned char motorFlag = 0;
    float limit = g_jointLimitInfinity;
    float force = 0.0f;
    WideStringStream motor;
    motor.ResetWideStringStream(node->GetAttribute(L"Motor", g_emptyString));
    ReadFloatFromStream(&motor.stream, &limit);
    ReadFloatFromStream(&motor.stream, &force);
    ReadByteFromStream(motor.stream, motorFlag);

    {
        unsigned int flags = 0;
        unsigned int bits = node->GetAttribute(L"PulleyFlags", g_emptyString).WideToLong();
        if (bits & 1)
            flags = 1;
        if (bits & 2)
            flags |= 2;

        ref->SetVector4Field(ref->GetTemplateView().FindFieldById(0x17e2), &pulley1.x);
        ref->SetVector4Field(ref->GetTemplateView().FindFieldById(0x17e3), &pulley2.x);
        ref->SetFloatField(ref->GetTemplateView().FindFieldById(0x17e4), &distance);
        ref->SetFloatField(ref->GetTemplateView().FindFieldById(0x17e5), &stiffness);
        ref->SetFloatField(ref->GetTemplateView().FindFieldById(0x17e6), &ratio);
        ref->SetFloatField(ref->GetTemplateView().FindFieldById(0x17e7), &limit);
        ref->SetFloatField(ref->GetTemplateView().FindFieldById(0x17e8), &force);
        unsigned char motorOn = motorFlag != 0;
        ref->SetByteField(ref->GetTemplateView().FindFieldById(0x17e9), &motorOn);
        ref->SetDwordField(ref->GetTemplateView().FindFieldById(0x17ea), &flags);
    }
}

// FUNCTION: 0x0059D380
void GraphicsStructures::XMLToGff4Converter::PushNodeType(const ECBase::ECString &name)
{
    unsigned int type = ParseNodeType(name);
    nodeStack.push_back(type);
}

// Keep the StreamData vector's push_back out of line as in the executable.
#pragma inline_depth(1)
// FUNCTION: 0x0059DD60
void GraphicsStructures::XMLToGff4Converter::ReadXMLData(void *node, void *out)
{
    StreamData *stream = ReadXMLStreamData(node);
    if (stream != 0)
    {
        PopNodeType();
        if (GetCurrentNodeType() == 10)
        {
            StoreSpawnVolumeData(stream, out);
            delete stream;
        }
        else
        {
            v0a8.push_back(stream);
        }
        PushNodeType(ECBase::ECString(L"Data"));
    }
}

#pragma inline_depth()

static __forceinline void SetFloatVal(Gff4::FlatRef *out, unsigned int id, const float *v)
{
    out->SetFloatField(out->GetTemplateView().FindFieldById(id), v);
}

static __forceinline void SetDwordVal(Gff4::FlatRef *out, unsigned int id, const unsigned int *v)
{
    out->SetDwordField(out->GetTemplateView().FindFieldById(id), v);
}

static __forceinline void SetByteVal(Gff4::FlatRef *out, unsigned int id, const unsigned char *v)
{
    out->SetByteField(out->GetTemplateView().FindFieldById(id), v);
}

// FUNCTION: 0x0059FD70
void GraphicsStructures::XMLToGff4Converter::ReadXMLNodeEmitter(XML_Document_Node *node, Gff4::FlatRef *out)
{
    unsigned char b;
    union {
        float f;
        unsigned int u;
        unsigned int cols;
    };
    float spawnSpread[2];
    float movementSpread[2];
    ParseFloatsText(node->GetAttribute(L"SpawnSpread", g_emptyString), 2, &spawnSpread[0]);
    ParseFloatsText(node->GetAttribute(L"MovementSpread", g_emptyString), 2, &movementSpread[0]);

    out->SetStringField(6000, &node->GetAttribute(L"Name", g_emptyString));
    out->SetStringField(0x1771, &node->GetAttribute(L"MaterialObject", g_emptyString));
    out->SetStringField(0x1772, &node->GetAttribute(L"MaterialLibrary", g_emptyString));

    SetFloatVal(out, 0x177b, &(f = node->GetAttribute(L"Birthrate", g_emptyString).WideToFloat()));
    SetFloatVal(out, 0x177c, &(f = node->GetAttribute(L"BirthrateRange", g_emptyString).WideToFloat()));
    SetFloatVal(out, 0x177d, &(f = node->GetAttribute(L"Life", g_emptyString).WideToFloat()));
    SetFloatVal(out, 0x177e, &(f = node->GetAttribute(L"LifeRange", g_emptyString).WideToFloat()));
    SetFloatVal(out, 0x177f, &(f = node->GetAttribute(L"ScaleRange", g_emptyString).WideToFloat()));
    SetFloatVal(out, 0x1780, &(f = node->GetAttribute(L"InitialSpeed", g_emptyString).WideToFloat()));
    SetFloatVal(out, 0x1781, &(f = node->GetAttribute(L"InitialSpeedRange", g_emptyString).WideToFloat()));
    SetFloatVal(out, 0x1782, &(f = node->GetAttribute(L"Acceleration", g_emptyString).WideToFloat()));
    SetFloatVal(out, 0x178f, &(f = node->GetAttribute(L"GravityMultiplier", g_emptyString).WideToFloat()));
    SetFloatVal(out, 0x189b, &(f = node->GetAttribute(L"InitialRotation", g_emptyString).WideToFloat()));
    SetFloatVal(out, 0x189c, &(f = node->GetAttribute(L"InitialRotationRange", g_emptyString).WideToFloat()));
    SetFloatVal(out, 0x1783, &(f = node->GetAttribute(L"InitialRotationSpeed", g_emptyString).WideToFloat()));
    SetFloatVal(out, 0x1784, &(f = node->GetAttribute(L"InitialRotationSpeedRange", g_emptyString).WideToFloat()));
    SetFloatVal(out, 0x1785, &(f = node->GetAttribute(L"RotationalAcceleration", g_emptyString).WideToFloat()));

    out->SetFloatField(out->GetTemplateView().FindFieldById(0x1787), &spawnSpread[0]);
    out->SetFloatField(out->GetTemplateView().FindFieldById(0x1788), &spawnSpread[1]);
    out->SetFloatField(out->GetTemplateView().FindFieldById(0x1789), &movementSpread[0]);
    out->SetFloatField(out->GetTemplateView().FindFieldById(0x178a), &movementSpread[1]);

    out->SetStringField(0x1828, &node->GetAttribute(L"TargetName", g_emptyString));
    SetFloatVal(out, 0x1829, &(f = node->GetAttribute(L"TargetAttraction", g_emptyString).WideToFloat()));
    SetFloatVal(out, 0x182a, &(f = node->GetAttribute(L"TargetRadius", g_emptyString).WideToFloat()));

    SetDwordVal(out, 0x1795,
                &(u = ParseOrientationBehavior(&node->GetAttribute(L"OrientationBehaviour", g_emptyString))));
    SetDwordVal(out, 0x1796,
                &(u = ParseParticleInheritance(&node->GetAttribute(L"ParticleInheritance", g_emptyString))));
    SetByteVal(out, 0x185a, &(b = (unsigned char)ParseEmitterType(&node->GetAttribute(L"EmitterType", g_emptyString))));

    SetByteVal(out, 0x178c,
               &(b = node->GetAttribute(L"BirthrateInParticlesPerMeter", g_emptyString).WideToLongSigned() != 0));
    SetByteVal(out, 0x178e,
               &(b = node->GetAttribute(L"ParticlesAffectedByWind", g_emptyString).WideToLongSigned() != 0));
    SetByteVal(out, 0x1790, &(b = node->GetAttribute(L"ParticlesFollowPath", g_emptyString).WideToLongSigned() != 0));
    SetByteVal(out, 0x1791, &(b = node->GetAttribute(L"LinkParticlesTogether", g_emptyString).WideToLongSigned() != 0));
    SetByteVal(out, 0x1792, &(b = node->GetAttribute(L"UpdateOnlyWhenVisible", g_emptyString).WideToLongSigned() != 0));
    SetByteVal(out, 0x1793,
               &(b = node->GetAttribute(L"EnableParticleCollisions", g_emptyString).WideToLongSigned() != 0));
    SetByteVal(out, 0x1794,
               &(b = node->GetAttribute(L"InheritVelocityInsteadOfPosition", g_emptyString).WideToLongSigned() != 0));
    SetByteVal(out, 0x182b,
               &(b = node->GetAttribute(L"SpawnDirectionTracksTarget", g_emptyString).WideToLongSigned() != 0));
    SetByteVal(out, 0x182c,
               &(b = node->GetAttribute(L"KillParticleWhenTargetHit", g_emptyString).WideToLongSigned() != 0));
    SetByteVal(out, 0x185f, &(b = node->GetAttribute(L"PhysicsEmitter", g_emptyString).WideToLongSigned() != 0));
    SetByteVal(out, 0x1863, &(b = node->GetAttribute(L"PhysicsObjectSpawn", g_emptyString).WideToLongSigned() != 0));

    SetFloatVal(out, 0x188a, &(f = node->GetAttribute(L"Bounciness", g_emptyString).WideToFloat()));
    SetFloatVal(out, 0x188b, &(f = node->GetAttribute(L"Friction", g_emptyString).WideToFloat()));
    out->SetStringField(0x188c, &node->GetAttribute(L"MeshParticleModel", g_emptyString));

    SetFloatVal(out, 0x1786, &(f = GetAttr(node, L"InvMovementSpreadUpdateDelay", L"1000").WideToFloat()));
    SetDwordVal(out, 0x18a4, &(u = GetAttr(node, L"UVDistributionSize", L"1").WideToLongSigned()));

    SetByteVal(out, 0x18a5, &(b = node->GetAttribute(L"IgnoreDistortion", g_emptyString).WideToLongSigned() != 0));
    SetByteVal(out, 0x18b1, &(b = node->GetAttribute(L"SplatEmitter", g_emptyString).WideToLongSigned() != 0));
    SetByteVal(out, 0x18b3, &(b = (unsigned char)node->GetAttribute(L"LOD", g_emptyString).WideToLongSigned()));

    Math::Vector4f axis(0.0f, 0.0f, 0.0f);
    ParseVector3Text(GetAttr(node, L"MeshParticleUpAxis", L"0 0 1"), &axis.x);
    out->SetVector4Field(out->GetTemplateView().FindFieldById(0x189e), &axis.x);

    ParseVector3Text(GetAttr(node, L"MeshParticleRollAxis", L"1 0 0"), &axis.x);
    out->SetVector4Field(out->GetTemplateView().FindFieldById(0x189f), &axis.x);

    Math::Vector4f worldAccel(0.0f, 0.0f, 0.0f);
    ParseVector3Text(GetAttr(node, L"WorldAxisAcceleration", L"0 0 0"), &worldAccel.x);
    out->SetVector4Field(out->GetTemplateView().FindFieldById(0x1896), &worldAccel.x);

    SetByteVal(out, 0x189a,
               &(b = node->GetAttribute(L"ObjectSpaceAcceleration", g_emptyString).WideToLongSigned() != 0));

    Math::Vector4f colorMult(0.0f, 0.0f, 0.0f, 0.0f);
    ParseVector4Text(GetAttr(node, L"AgeMapColorMultiplier", "1 1 1 1"), &colorMult.x);
    out->SetDword4Field(out->GetTemplateView().FindFieldById(0x1887), (const unsigned int *)&colorMult.x);

    SetFloatVal(out, 0x1888, &(f = GetAttr(node, L"AgeMapScaleXMultiplier", "1").WideToFloat()));
    SetFloatVal(out, 0x1889, &(f = GetAttr(node, L"AgeMapScaleYMultiplier", "1").WideToFloat()));

    unsigned int rows = node->GetAttribute(L"FlipbookRows", g_emptyString).WideToLong();
    cols = node->GetAttribute(L"FlipbookColumns", g_emptyString).WideToLong();
    unsigned int flipType = ParseFlipbookType(&node->GetAttribute(L"FlipbookType", g_emptyString));

    if (rows > 255)
    {
        rows = 1;
    }
    if (cols > 255)
    {
        cols = 1;
    }
    _ReadWriteBarrier();
    if (flipType > 255)
    {
        flipType = 0;
    }
    if (rows == 1 && cols == 1 && flipType == 1)
    {
        flipType = 0;
    }

    float fps;
    SetFloatVal(out, 0x1824, &(fps = node->GetAttribute(L"FramesPerSecond", g_emptyString).WideToFloat()));
    SetByteVal(out, 0x182d, &(b = (unsigned char)flipType));
    SetByteVal(out, 0x1825, &(b = (unsigned char)rows));
    SetByteVal(out, 0x1826, &(b = (unsigned char)cols));
    SetByteVal(out, 0x1827, &(b = node->GetAttribute(L"RandomStartFrame", g_emptyString).WideToLong() != 0));
    out->SetStringField(0x18b5, &node->GetAttribute(L"UserParamName", g_emptyString));
    SetByteVal(out, 0x18c4, &(b = node->GetAttribute(L"UseVariationTint", g_emptyString).WideToLongSigned() != 0));
}

// FUNCTION: 0x005A7900
void GraphicsStructures::XMLToGff4Converter::DefineMMHTemplates(void *xmlNode, Gff4::FlatFile *flatFile)
{
    {
        Gff4::Template t(0x61746164); // 'data'
        t.AddField(0x1817, 4);
        t.AddField(0x1818, 0);
        t.AddField(0x1819, 4);
        t.AddField(0x181b, 0);
        t.AddField(0x181c, 0);
        t.AddField(0x181d, 4);
        t.AddField(0x181e, 4);
        t.AddField(0x181f, 4);
        AddTemplateField(t, 0x10, 0x8000000a);
        AddTemplateField(t, 8, 0x80000002);
        tmplData = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x6c727477); // 'wtrl'
        t.AddField(6000, 0xe);
        t.AddField(0x1771, 0xe);
        t.AddField(0x1894, 8);
        t.AddField(0x1895, 8);
        t.AddField(0x18c4, 0);
        AddTemplateField(t, 6999, 0xa000ffff);
        tmplWeaponTrail = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x786f6262); // 'bbox'
        t.AddField(0x17a6, 0xc);
        t.AddField(0x17a7, 0xc);
        tmplBoundingBox = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x73646e62); // 'bnds'
        AddTemplateField(t, 0x1f51, 0xc);
        AddTemplateField(t, 0x1f52, 0xc);
        AddTemplateField(t, 0x1f53, 0xc);
        tmplBounds = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x74727078); // 'xprt'
        t.AddField(0x185e, 4);
        t.AddField(0x17a4, 0xe);
        t.AddField(0x17a5, 4);
        t.AddField(0x1882, 4);
        tmplExport = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x72747461); // 'attr'
        t.AddField(0x17a1, 0xe);
        t.AddField(0x17a2, 0xe);
        tmplAttribute = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x61746f72); // 'rota'
        t.AddField(0x17a0, 0xd);
        tmplRotation = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x6c737274); // 'trsl'
        t.AddField(0x179f, 0xc);
        tmplTranslation = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x6c616373); // 'scal'
        t.AddField(0x1886, 8);
        tmplScale = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x20747461); // 'att '
        t.AddField(0x1851, 4);
        t.AddField(0x1853, 0);
        t.AddField(0x1854, 0);
        t.AddField(0x1855, 0xe);
        t.AddField(0x1856, 4);
        t.AddField(0x1857, 10);
        tmplClothAttachment = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x6c746163); // 'catl'
        AddTemplateField(t, 6999, 0xa000ffff);
        tmplClothAttachmentList = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x6c647476); // 'vtdl'
        t.AddField(0x1f5a, 5);
        t.AddField(0x1f5b, 5);
        t.AddField(0x1f5c, 4);
        t.AddField(0x1f5d, 4);
        t.AddField(0x1f5e, 4);
        t.AddField(0x1f5f, 4);
        tmplVertexDecl = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x7267736d); // 'msgr'
        t.AddField(6000, 0xe);
        t.AddField(8000, 4);
        t.AddField(0x1f41, 4);
        t.AddField(0x1f42, 4);
        t.AddField(0x1f43, 4);
        t.AddField(0x1f44, 4);
        AddTemplateField(t, 0x1f56, 0x80000000);
        AddTemplateField(t, 0x1f57, 0x80000000);
        AddTemplateField(t, 0x1f54, (unsigned int)tmplBounds | 0x40000000);
        AddTemplateField(t, 0x1f59, (unsigned int)tmplVertexDecl | 0xc0000000);
        tmplMeshGroup = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x746c636e); // 'nclt'
        t.AddField(6000, 0xe);
        t.AddField(0x1774, 0xe);
        t.AddField(0x1771, 0xe);
        t.AddField(0x1772, 0xe);
        t.AddField(0x1820, 0);
        t.AddField(0x1833, 8);
        t.AddField(0x1834, 8);
        t.AddField(0x1835, 8);
        t.AddField(0x1836, 8);
        t.AddField(0x1837, 8);
        t.AddField(0x1838, 8);
        t.AddField(0x1839, 8);
        t.AddField(0x183a, 8);
        t.AddField(0x183b, 8);
        t.AddField(0x183c, 8);
        t.AddField(0x183d, 8);
        t.AddField(0x183e, 4);
        t.AddField(0x183f, 10);
        t.AddField(0x1840, 8);
        t.AddField(0x1841, 8);
        t.AddField(0x1843, 0);
        t.AddField(0x1844, 0);
        t.AddField(0x1845, 0);
        t.AddField(0x1846, 0);
        t.AddField(0x1847, 0);
        t.AddField(0x1848, 0);
        t.AddField(0x1849, 0);
        t.AddField(0x184a, 0);
        t.AddField(0x184b, 0);
        t.AddField(0x184c, 0);
        t.AddField(0x184d, 0);
        t.AddField(0x184e, 0);
        t.AddField(0x184f, 0);
        t.AddField(0x1850, 0);
        t.AddField(0x17af, 0);
        t.AddField(0x17b0, 0);
        t.AddField(0x17b1, 0);
        t.AddField(0x17b2, 0);
        t.AddField(0x17b3, 0);
        t.AddField(0x17b4, 0);
        t.AddField(0x17b5, 0);
        t.AddField(0x1822, 0);
        t.AddField(0x1823, 0);
        t.AddField(0x17b6, 0);
        t.AddField(0x18a1, 0);
        t.AddField(0x1885, 0);
        t.AddField(0x1897, 0);
        AddTemplateField(t, 0x1858, 0x80000000);
        AddTemplateField(t, 0x1859, (unsigned int)tmplMeshGroup | 0x40000000);
        AddTemplateField(t, 6999, 0xa000ffff);
        tmplCloth = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x74737263); // 'crst'
        t.AddField(6000, 0xe);
        t.AddField(0x185b, 0);
        AddTemplateField(t, 6999, 0xa000ffff);
        tmplCrust = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x6e72746e); // 'ntrn'
        t.AddField(6000, 0xe);
        t.AddField(0x1774, 0xe);
        t.AddField(0x1771, 0xe);
        t.AddField(0x1772, 0xe);
        AddTemplateField(t, 6999, 0xa000ffff);
        tmplTerrain = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x74616d65); // 'emat'
        t.AddField(0x1866, 4);
        t.AddField(0x1867, 0xe);
        t.AddField(0x18c6, 0);
        t.AddField(0x18c7, 0);
        tmplEmitterAttachment = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x73616d65); // 'emas'
        AddTemplateField(t, 6999, 0xa000ffff);
        tmplEmitterAttachmentList = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x766e7073); // 'spnv'
        t.AddField(0x179d, 0);
        t.AddField(0x179e, 0);
        t.AddField(0x1893, 0);
        t.AddField(0x188d, 0);
        t.AddField(0x188e, 8);
        t.AddField(0x188f, 8);
        t.AddField(0x1890, 10);
        t.AddField(0x1891, 10);
        t.AddField(0x1892, 10);
        AddTemplateField(t, 6999, 0xa000ffff);
        tmplSpawnVolume = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x6c656d61); // 'amel'
        t.AddField(0x1798, 8);
        t.AddField(0x1799, 8);
        t.AddField(0x179a, 8);
        t.AddField(0x179b, 0xf);
        tmplAgeMapElement = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x70616d61); // 'amap'
        t.AddField(0x1797, 4);
        AddTemplateField(t, 6999, 0xa000ffff);
        tmplAgeMap = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x746d656e); // 'nemt'
        t.AddField(6000, 0xe);
        t.AddField(0x1771, 0xe);
        t.AddField(0x1772, 0xe);
        t.AddField(0x177b, 8);
        t.AddField(0x177c, 8);
        t.AddField(0x177d, 8);
        t.AddField(0x177e, 8);
        t.AddField(0x177f, 8);
        t.AddField(0x1780, 8);
        t.AddField(0x1781, 8);
        t.AddField(0x1782, 8);
        t.AddField(0x189b, 8);
        t.AddField(0x189c, 8);
        t.AddField(0x1783, 8);
        t.AddField(0x1784, 8);
        t.AddField(0x1785, 8);
        t.AddField(0x1786, 8);
        t.AddField(0x1787, 8);
        t.AddField(0x1788, 8);
        t.AddField(0x1789, 8);
        t.AddField(0x178a, 8);
        t.AddField(0x1828, 0xe);
        t.AddField(0x1829, 8);
        t.AddField(0x182a, 8);
        t.AddField(0x1795, 4);
        t.AddField(0x1796, 4);
        t.AddField(0x185a, 0);
        t.AddField(0x178c, 0);
        t.AddField(0x178e, 0);
        t.AddField(0x178f, 8);
        t.AddField(0x1790, 0);
        t.AddField(0x1791, 0);
        t.AddField(0x1792, 0);
        t.AddField(0x1793, 0);
        t.AddField(0x1794, 0);
        t.AddField(0x182b, 0);
        t.AddField(0x182c, 0);
        t.AddField(0x185f, 0);
        t.AddField(0x1863, 0);
        t.AddField(0x1887, 0xf);
        t.AddField(0x1888, 8);
        t.AddField(0x1889, 8);
        t.AddField(0x188c, 0xe);
        t.AddField(0x188a, 8);
        t.AddField(0x188b, 8);
        t.AddField(0x1896, 10);
        t.AddField(0x1899, 0);
        t.AddField(0x189a, 0);
        t.AddField(0x18a4, 4);
        t.AddField(0x18b1, 0);
        t.AddField(0x189e, 10);
        t.AddField(0x189f, 10);
        t.AddField(0x1824, 8);
        t.AddField(0x182d, 0);
        t.AddField(0x1825, 0);
        t.AddField(0x1826, 0);
        t.AddField(0x1827, 0);
        t.AddField(0x18a5, 0);
        t.AddField(0x18b5, 0xe);
        t.AddField(0x18b3, 0);
        t.AddField(0x18c4, 0);
        AddTemplateField(t, 6999, 0xa000ffff);
        tmplEmitter = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x616c7073); // 'spla'
        t.AddField(0x18a6, 8);
        t.AddField(0x18a7, 8);
        t.AddField(0x18a8, 4);
        t.AddField(0x18a9, 4);
        t.AddField(0x18aa, 8);
        t.AddField(0x18ab, 8);
        t.AddField(0x18ac, 0);
        t.AddField(0x18ad, 8);
        t.AddField(0x18ae, 0);
        t.AddField(0x18af, 0);
        t.AddField(0x18b0, 0);
        t.AddField(0x18b4, 0xe);
        t.AddField(0x18c5, 0);
        t.AddField(0x18c8, 0xf);
        AddTemplateField(t, 6999, 0xa000ffff);
        tmplSplat = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x676d656e); // 'nemg'
        t.AddField(6000, 0xe);
        t.AddField(0x1771, 0xe);
        AddTemplateField(t, 6999, 0xa000ffff);
        tmplEmitterGroup = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x72706c6e); // 'nlpr'
        t.AddField(6000, 0xe);
        AddTemplateField(t, 6999, 0xa000ffff);
        tmplLightProbe = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x6c66726e); // 'nrfl'
        t.AddField(0xc20, 0xe);
        tmplReflection = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x7272696e); // 'nirr'
        t.AddField(0x186d, 0xe);
        t.AddField(0x18c0, 0x10);
        t.AddField(0x18c1, 0x10);
        t.AddField(0x18c2, 0x10);
        tmplIrradiance = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x746c616e); // 'nalt'
        t.AddField(6000, 0xe);
        t.AddField(0x177a, 0xf);
        t.AddField(0x18c4, 0);
        AddTemplateField(t, 6999, 0xa000ffff);
        tmplAmbientLight = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x746c706e); // 'nplt'
        t.AddField(6000, 0xe);
        t.AddField(0x1774, 5);
        t.AddField(0x1777, 0xf);
        t.AddField(0x1778, 8);
        t.AddField(0x1869, 8);
        t.AddField(0x186a, 8);
        t.AddField(0x186b, 8);
        t.AddField(0x1779, 0);
        t.AddField(0x1898, 0);
        t.AddField(0x18c3, 0);
        t.AddField(0x18c9, 0);
        t.AddField(0x18c4, 0);
        AddTemplateField(t, 6999, 0xa000ffff);
        tmplPointLight = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x70727375); // 'usrp'
        t.AddField(6000, 0xe);
        AddTemplateField(t, 6999, 0xa000ffff);
        tmplUserProp = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x70616e73); // 'snap'
        t.AddField(6000, 0xe);
        AddTemplateField(t, 6999, 0xa000ffff);
        tmplSnap = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x67746d65); // 'emtg'
        t.AddField(6000, 0xe);
        AddTemplateField(t, 6999, 0xa000ffff);
        tmplEmitterTarget = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x65646f6e); // 'node'
        t.AddField(6000, 0xe);
        t.AddField(0x18ba, 0);
        t.AddField(0x186e, 5);
        AddTemplateField(t, 6999, 0xa000ffff);
        tmplNode = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x6868736d); // 'mshh'
        t.AddField(6000, 0xe);
        t.AddField(0x18a3, 0xe);
        t.AddField(0x1776, 0xe);
        t.AddField(0x1774, 0xe);
        t.AddField(0x1771, 0xe);
        t.AddField(0x1772, 0xe);
        t.AddField(0x1820, 0);
        t.AddField(0x1821, 0);
        t.AddField(0x18a0, 0);
        t.AddField(0x189d, 0);
        t.AddField(0x1831, 0);
        t.AddField(0x1832, 0);
        t.AddField(0x18be, 0);
        t.AddField(0x18bf, 0xf);
        AddTemplateField(t, 0x186f, 0x80000004);
        t.AddField(0x18c4, 0);
        AddTemplateField(t, 6999, 0xa000ffff);
        t.AddField(0x18ca, 0);
        tmplMesh = flatFile->AddAlignedTemplate(&t);
    }

    Gff4::Template root(0x686c646d); // 'mdlh'
    root.AddField(6000, 0xe);
    root.AddField(0x1775, 0xe);
    root.AddField(0x1868, 0xe);
    root.AddField(0x1870, 4);
    root.AddField(0x1883, 4);
    AddTemplateField(root, 0x18a2, 0x8000000e);

    if (GetAttr(*(XML_Document_Node **)xmlNode, L"UseRemoteMaterial", L"0").WideToLong() != 0)
    {
        root.AddField(0x18bc, 0xc);
        root.AddField(0x18b7, 0xe);
        root.AddField(0x18b8, 8);
        root.AddField(0x18b9, 0);
        root.AddField(0x18bb, 8);
    }
    if (GetAttr(*(XML_Document_Node **)xmlNode, L"PreSimulateTime", g_emptyString).size() != 0)
    {
        root.AddField(0x18bd, 8);
    }
    AddTemplateField(root, 6999, 0xa000ffff);
    flatFile->SetRootTemplate(&root);
}

// FUNCTION: 0x005AA420
void GraphicsStructures::XMLToGff4Converter::DefinePHYTemplates(Gff4::FlatFile *flatFile)
{
    {
        Gff4::Template t(0x6a687073);
        t.AddField(0x17ca, 10);
        t.AddField(0x17cb, 8);
        t.AddField(0x17cc, 10);
        t.AddField(0x17cd, 10);
        t.AddField(0x17ce, 10);
        t.AddField(0x17cf, 10);
        t.AddField(0x17d0, 10);
        t.AddField(0x17d1, 10);
        t.AddField(0x17d2, 4);
        t.AddField(0x17d3, 4);
        tmplPhySpherical = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x6a766572);
        t.AddField(0x17d4, 10);
        t.AddField(0x17d5, 10);
        t.AddField(0x17d6, 8);
        t.AddField(0x17d7, 8);
        t.AddField(0x17d8, 4);
        t.AddField(0x17d9, 10);
        t.AddField(0x17da, 8);
        t.AddField(0x17db, 8);
        t.AddField(0x17dc, 0);
        t.AddField(0x17dd, 4);
        tmplPhyRevolute = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x6a796c70);
        t.AddField(0x17e2, 10);
        t.AddField(0x17e3, 10);
        t.AddField(0x17e4, 8);
        t.AddField(0x17e5, 8);
        t.AddField(0x17e6, 8);
        t.AddField(0x17e7, 8);
        t.AddField(0x17e8, 8);
        t.AddField(0x17e9, 0);
        t.AddField(0x17ea, 4);
        tmplPhyPulley = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x6a737270);
        tmplPhyPrismaticSpring = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x6a706970);
        tmplPhyPrismatic = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x6a647866);
        tmplPhyFixed = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x6a747364);
        t.AddField(0x17de, 8);
        t.AddField(0x17df, 8);
        t.AddField(0x17e0, 10);
        t.AddField(0x17e1, 4);
        tmplPhyDistance = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x206a3664);
        t.AddField(0x17eb, 4);
        t.AddField(0x17ec, 4);
        t.AddField(0x17ed, 4);
        t.AddField(0x17ee, 4);
        t.AddField(0x17ef, 4);
        t.AddField(0x17f0, 4);
        t.AddField(0x17f1, 0xc);
        t.AddField(0x17f2, 0xc);
        t.AddField(0x17f3, 0xc);
        t.AddField(0x17f4, 0xc);
        t.AddField(0x17f5, 0xc);
        t.AddField(0x17f6, 0xd);
        t.AddField(0x17f7, 4);
        t.AddField(0x17f8, 8);
        t.AddField(0x17f9, 8);
        t.AddField(0x17fa, 8);
        t.AddField(0x17fc, 4);
        t.AddField(0x17f8, 8);
        t.AddField(0x17fd, 8);
        t.AddField(0x17fe, 8);
        t.AddField(0x17ff, 4);
        t.AddField(0x1800, 8);
        t.AddField(0x1801, 8);
        t.AddField(0x1802, 8);
        t.AddField(0x1803, 4);
        t.AddField(0x1804, 8);
        t.AddField(0x1805, 8);
        t.AddField(0x1806, 8);
        t.AddField(0x1807, 4);
        t.AddField(0x1808, 8);
        t.AddField(0x1809, 8);
        t.AddField(0x180a, 8);
        t.AddField(0x180b, 4);
        t.AddField(0x180c, 8);
        t.AddField(0x180d, 8);
        t.AddField(0x180e, 8);
        t.AddField(0x180f, 10);
        t.AddField(0x1810, 10);
        t.AddField(0x1811, 10);
        t.AddField(0x1812, 8);
        t.AddField(0x1813, 8);
        t.AddField(0x1814, 8);
        t.AddField(0x1815, 4);
        t.AddField(0x1816, 4);
        tmplPhyJointD6 = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x6a6c7963);
        tmplPhyCylinder = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x20746e6a);
        t.AddField(0x17be, 0xe);
        t.AddField(0x17bf, 4);
        t.AddField(0x17c1, 10);
        t.AddField(0x17c2, 10);
        t.AddField(0x17c3, 10);
        t.AddField(0x17c4, 10);
        t.AddField(0x17c5, 10);
        t.AddField(0x17c6, 10);
        t.AddField(0x17c7, 8);
        t.AddField(0x17c8, 8);
        t.AddField(0x17c9, 0);
        AddTemplateField(t, 0x17c0, 0x2000ffff);
        tmplPhyJoint = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x73787663);
        AddTemplateField(t, 0x17bd, 0x80000000);
        tmplPhyConvex = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x7368736d);
        t.AddField(0x17ba, 4);
        t.AddField(0x17bb, 4);
        t.AddField(0x17bc, 8);
        AddTemplateField(t, 0x17bd, 0x80000000);
        tmplPhyMesh = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x73687073);
        t.AddField(0x17b8, 8);
        tmplPhySphere = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x73706163);
        t.AddField(0x17b8, 8);
        t.AddField(0x17b9, 8);
        tmplPhyCapsule = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x73786f62);
        t.AddField(0x17b7, 10);
        tmplPhyBox = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x70616873);
        t.AddField(0x17aa, 4);
        t.AddField(0x1861, 0xe);
        t.AddField(0x17ab, 0xe);
        t.AddField(0x17ac, 0xd);
        t.AddField(0x17ad, 0xc);
        t.AddField(0x1865, 4);
        t.AddField(0x1860, 8);
        t.AddField(0x17af, 0);
        t.AddField(0x17b0, 0);
        t.AddField(0x17b1, 0);
        t.AddField(0x17b2, 0);
        t.AddField(0x17b3, 0);
        t.AddField(0x17b4, 0);
        t.AddField(0x17b5, 0);
        t.AddField(0x1822, 0);
        t.AddField(0x1823, 0);
        t.AddField(0x17b6, 0);
        t.AddField(0x18a1, 0);
        t.AddField(0x1885, 0);
        t.AddField(0x1897, 0);
        t.AddField(0x1864, 0);
        t.AddField(0x186c, 0);
        AddTemplateField(t, 0x1b56, 0x2000ffff);
        AddTemplateField(t, 6999, 0xa000ffff);
        tmplPhyShape = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x6a626f63);
        t.AddField(0x17a8, 8);
        t.AddField(0x17a9, 4);
        t.AddField(0x1865, 4);
        AddTemplateField(t, 6999, 0xa000ffff);
        tmplPhyCollisionObject = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x65646f6e);
        t.AddField(6000, 0xe);
        t.AddField(0x18ba, 0);
        AddTemplateField(t, 6999, 0xa000ffff);
        tmplNode = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x6868736d);
        t.AddField(6000, 0xe);
        AddTemplateField(t, 6999, 0xa000ffff);
        tmplMesh = flatFile->AddAlignedTemplate(&t);
    }
    {
        Gff4::Template t(0x686c646d);
        t.AddField(6000, 0xe);
        AddTemplateField(t, 6999, 0xa000ffff);
        flatFile->SetRootTemplate(&t);
    }
}

// FUNCTION: 0x005AB820
bool GraphicsStructures::XMLToGff4Converter::BuildMMH(unsigned char **outData, int *outSize, unsigned int platform)
{
    if (root == 0)
    {
        return false;
    }
    DefineMMHTemplates(root, &f108);
    Gff4::FlatRef ref;
    f108.GetRootRef(&ref);
    ReadXMLModelNodes(root, &ref);
    f108.BuildImage(platform, outData, outSize);
    return true;
}

// FUNCTION: 0x005AB880
bool GraphicsStructures::XMLToGff4Converter::BuildPHY(unsigned char **outData, int *outSize, unsigned char *hasPhysics,
                                                      unsigned int platform)
{
    *hasPhysics = 0;
    if (root == 0)
    {
        return false;
    }
    DefinePHYTemplates(&f1b4);
    Gff4::FlatRef ref;
    f1b4.GetRootRef(&ref);
    unsigned char r = ReadXMLPhysicsNodes(root, &ref);
    *hasPhysics = r;
    f1b4.BuildImage(platform, outData, outSize);
    return true;
}
