#include "GraphicsStructures/XMLToGff4Converter.h"
#include "XML_Document_Node.h"
#include "WideStringStream.h"
#include "Gff4/FlatRef.h"
#include "Gff4/TemplateView.h"
#include "Math/Vector3f.h"
#include "Math/Vector4f.h"

#include <utility>
#include <string.h>

extern ECBase::ECString g_emptyString;
extern float g_jointLimitInfinity;

// The XML drive tuple stores the drive type followed by spring, damping, and force limit.
typedef std::pair<unsigned int, Vector3> JointDrive;

static __forceinline JointDrive DefaultJointDrive()
{
    return JointDrive(0, Vector3(0.0f, 0.0f, g_jointLimitInfinity));
}

typedef Math::Vector4f Vec4;

namespace GraphicsStructures
{
__forceinline const Vec4 *GetZeroVector4()
{
    static Vec4 s_zero(0.0f, 0.0f, 0.0f, 0.0f);
    return &s_zero;
}
} // namespace GraphicsStructures

static __forceinline void SetDwordById(Gff4::FlatRef *ref, unsigned int id, const unsigned int &val)
{
    ref->SetDwordField(ref->GetTemplateView().FindFieldById(id), &val);
}

static __forceinline void SetFloatById(Gff4::FlatRef *ref, unsigned int id, const float &val)
{
    ref->SetFloatField(ref->GetTemplateView().FindFieldById(id), &val);
}

// The original caller sees the body of SetFloatField and still calls it out of line.
__declspec(noinline) inline void Gff4::FlatRef::SetFloatField(void *field, const float *value)
{
    if (field)
        *static_cast<float *>(GetFieldPtr(field)) = *value;
}

static __forceinline void WriteJointDrive(Gff4::FlatRef *ref, unsigned int firstField, const JointDrive &drive)
{
    SetDwordById(ref, firstField, drive.first);
    SetFloatById(ref, firstField + 1, drive.second.x);
    SetFloatById(ref, firstField + 2, drive.second.y);
    SetFloatById(ref, firstField + 3, drive.second.z);
}

static __forceinline void WriteJointLimit(Gff4::FlatRef *ref, unsigned int id, const Vec4 &limit)
{
    ref->SetVector4Field(reinterpret_cast<Gff4::FieldRef *>(ref->GetTemplateView().FindFieldById(id)), &limit.x);
}

// FUNCTION: 0x0059A400
void GraphicsStructures::XMLToGff4Converter::ReadXMLJointD6(XML_Document_Node *xmlNode, Gff4::FlatRef *ref)
{
    ECBase::ECString text;

    text = xmlNode->GetAttribute(L"DriveAngVel", g_emptyString);
    Vector3f driveAngVel;
    if (text.empty())
        driveAngVel.simd = Vector3f::Zero().simd;
    else
        ParseVector3Text(text, &driveAngVel.x);

    text = xmlNode->GetAttribute(L"DriveLinVel", g_emptyString);
    Vector3f driveLinVel;
    if (text.empty())
        driveLinVel.simd = Vector3f::Zero().simd;
    else
        ParseVector3Text(text, &driveLinVel.x);

    text = xmlNode->GetAttribute(L"DriveOrientation", g_emptyString);
    Vec4 driveOrientation(0.0f, 0.0f, 0.0f, 1.0f);
    if (text.empty())
    {
        driveOrientation.x = 0.0f;
        driveOrientation.y = 0.0f;
        driveOrientation.z = 0.0f;
        driveOrientation.w = 1.0f;
    }
    else
    {
        ParseVector4Text(text, &driveOrientation.x);
    }

    text = xmlNode->GetAttribute(L"DrivePos", g_emptyString);
    Vector3f drivePos;
    if (text.empty())
        drivePos.simd = Vector3f::Zero().simd;
    else
        ParseVector3Text(text, &drivePos.x);

    text = xmlNode->GetAttribute(L"GearRatio", g_emptyString);
    float gearRatio = text.empty() ? 1.0f : text.WideToFloat();

    text = xmlNode->GetAttribute(L"LinearLimit", g_emptyString);
    Vec4 linearLimit(0.0f, 0.0f, 0.0f, 1.0f);
    if (text.empty())
        memcpy(&linearLimit, GetZeroVector4(), sizeof(linearLimit));
    else
        ParseVector4Text(text, &linearLimit.x);

    text = xmlNode->GetAttribute(L"ProjectionAngle", g_emptyString);
    float projAngle = text.empty() ? 0.08726640045642853f : text.WideToFloat();

    text = xmlNode->GetAttribute(L"ProjectionDistance", g_emptyString);
    float projDist = text.empty() ? 0.10000000149011612f : text.WideToFloat();

    text = xmlNode->GetAttribute(L"SlerpDrive", g_emptyString);
    JointDrive slerpDrive = DefaultJointDrive();
    if (text.empty())
        slerpDrive = DefaultJointDrive();
    else
        ParseIntAndVector3Text(text, &slerpDrive);

    text = xmlNode->GetAttribute(L"Swing1Limit", g_emptyString);
    Vec4 swing1Limit(0.0f, 0.0f, 0.0f, 1.0f);
    if (text.empty())
        memcpy(&swing1Limit, GetZeroVector4(), sizeof(swing1Limit));
    else
        ParseVector4Text(text, &swing1Limit.x);

    text = xmlNode->GetAttribute(L"Swing1Motion", g_emptyString);
    unsigned int swing1Motion = text.empty() ? 2 : text.WideToLong();

    text = xmlNode->GetAttribute(L"Swing2Limit", g_emptyString);
    Vec4 swing2Limit(0.0f, 0.0f, 0.0f, 1.0f);
    if (text.empty())
        memcpy(&swing2Limit, GetZeroVector4(), sizeof(swing2Limit));
    else
        ParseVector4Text(text, &swing2Limit.x);

    text = xmlNode->GetAttribute(L"Swing2Motion", g_emptyString);
    unsigned int swing2Motion = text.empty() ? 2 : text.WideToLong();

    text = xmlNode->GetAttribute(L"SwingDrive", g_emptyString);
    JointDrive swingDrive = DefaultJointDrive();
    if (text.empty())
        swingDrive = DefaultJointDrive();
    else
        ParseIntAndVector3Text(text, &swingDrive);

    text = xmlNode->GetAttribute(L"TwistDrive", g_emptyString);
    JointDrive twistDrive = DefaultJointDrive();
    if (text.empty())
        twistDrive = DefaultJointDrive();
    else
        ParseIntAndVector3Text(text, &twistDrive);

    text = xmlNode->GetAttribute(L"TwistMotion", g_emptyString);
    unsigned int twistMotion = text.empty() ? 2 : text.WideToLong();

    text = xmlNode->GetAttribute(L"XMotion", g_emptyString);
    unsigned int xMotion = text.empty() ? 2 : text.WideToLong();

    text = xmlNode->GetAttribute(L"YMotion", g_emptyString);
    unsigned int yMotion = text.empty() ? 2 : text.WideToLong();

    text = xmlNode->GetAttribute(L"ZMotion", g_emptyString);
    unsigned int zMotion = text.empty() ? 2 : text.WideToLong();

    text = xmlNode->GetAttribute(L"XDrive", g_emptyString);
    JointDrive xDrive = DefaultJointDrive();
    if (text.empty())
        xDrive = DefaultJointDrive();
    else
        ParseIntAndVector3Text(text, &xDrive);

    text = xmlNode->GetAttribute(L"YDrive", g_emptyString);
    JointDrive yDrive = DefaultJointDrive();
    if (text.empty())
        yDrive = DefaultJointDrive();
    else
        ParseIntAndVector3Text(text, &yDrive);

    text = xmlNode->GetAttribute(L"ZDrive", g_emptyString);
    JointDrive zDrive = DefaultJointDrive();
    if (text.empty())
        zDrive = DefaultJointDrive();
    else
        ParseIntAndVector3Text(text, &zDrive);

    Vec4 twistLow(0.0f, 0.0f, 0.0f, 1.0f);
    Vec4 twistHigh(0.0f, 0.0f, 0.0f, 1.0f);
    WideStringStream stream;
    stream.ResetWideStringStream(xmlNode->GetAttribute(L"TwistLimit", g_emptyString));
    ReadVector4FromStream(&stream, &twistLow.x);
    ReadVector4FromStream(&stream, &twistHigh.x);

    int projMode = 0;
    int projectionInput = xmlNode->GetAttribute(L"ProjectionMode", g_emptyString).WideToLong();
    switch (projectionInput)
    {
    case 0:
        projMode = 0;
        break;
    case 1:
        projMode = 1;
        break;
    }

    int d6Flags = 0;
    int flagsInput = xmlNode->GetAttribute(L"D6Flags", g_emptyString).WideToLong();
    switch (flagsInput)
    {
    case 1:
        d6Flags = 1;
        break;
    case 2:
        d6Flags = 2;
        break;
    }

    SetDwordById(ref, 0x17eb, xMotion);
    SetDwordById(ref, 0x17ec, yMotion);
    SetDwordById(ref, 0x17ed, zMotion);
    SetDwordById(ref, 0x17ee, swing1Motion);
    Gff4::TemplateView swingView;
    ref->SetDwordField(ref->GetTemplateView(&swingView)->FindFieldById(0x17ef), &swing2Motion);
    SetDwordById(ref, 0x17f0, twistMotion);

    WriteJointLimit(ref, 0x17f1, linearLimit);
    WriteJointLimit(ref, 0x17f2, swing1Limit);
    WriteJointLimit(ref, 0x17f3, swing2Limit);
    WriteJointLimit(ref, 0x17f4, twistLow);
    WriteJointLimit(ref, 0x17f5, twistHigh);
    ref->SetFloat4Field(ref->GetTemplateView().FindFieldById(0x17f6), &driveOrientation.x);
    WriteJointDrive(ref, 0x17f7, xDrive);
    WriteJointDrive(ref, 0x17fb, yDrive);
    WriteJointDrive(ref, 0x17ff, zDrive);
    WriteJointDrive(ref, 0x1803, swingDrive);
    WriteJointDrive(ref, 0x1807, twistDrive);
    WriteJointDrive(ref, 0x180b, slerpDrive);

    ref->SetVector4Field(ref->GetTemplateView().FindFieldById(0x180f), &drivePos.x);
    ref->SetVector4Field(ref->GetTemplateView().FindFieldById(0x1810), &driveLinVel.x);
    ref->SetVector4Field(ref->GetTemplateView().FindFieldById(0x1811), &driveAngVel.x);

    SetFloatById(ref, 0x1812, projDist);
    SetFloatById(ref, 0x1813, projAngle);
    SetFloatById(ref, 0x1814, gearRatio);

    SetDwordById(ref, 0x1815, static_cast<unsigned int>(projMode));
    SetDwordById(ref, 0x1816, static_cast<unsigned int>(d6Flags));
}
