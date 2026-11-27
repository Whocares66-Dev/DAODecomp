#include "GraphicsStructures/XMLToGff4Converter.h"
#include "XML_Document_Node.h"
#include "Math/Vector3f.h"
#include "WideStringStream.h"

extern ECBase::ECString g_emptyString;
extern float g_jointLimitInfinity;

// FUNCTION: 0x0059BB60
void GraphicsStructures::XMLToGff4Converter::ReadXMLJointPulley(
    XML_Document_Node* node, Gff4::FlatRef* ref)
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
