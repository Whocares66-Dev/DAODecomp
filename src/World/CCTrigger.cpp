#include "CCTriggerAreaTransition.h"
#include "CCTriggerAudioMusicVolume.h"
#include "CCTriggerAudioVolume.h"
#include "CCTriggerTrap.h"
#include "Math/Vector4f.h"
#include "CCTrigger.h"
#include "Gff4/RootedFile.h" // verified class header (tools/adopt.py)
#include <math.h>
#include <string>
#include <vector>
#include "CCObject.h"
#include "CClientExoApp.h"
#include "AIMaster.h"
#include "CCModule.h"
#include "Gff4/Template.h" // verified class header (tools/adopt.py)

__forceinline float Abs(float v)
{
    return (float)fabs(v);
}

// 0x0079ADD0 CCTrigger::~CCTrigger.

// the exe calls these out of line
namespace std
{
template <> basic_string<wchar_t>::~basic_string();
template <> void vector<void*>::_Tidy() throw();
}

namespace SaveSchema
{
void __cdecl AddObjectEventScriptField(void* builder, void* arg);
void __cdecl AddCommandListAndActionQueueFields(Gff4::Template* builder, void* arg);
}

// From src/World/0x0067A690_CCTrigger_Create.cpp
// FUNCTION: 0x0067A690
void* CCTrigger::Create(int type)
{
    switch (type) {
    case 0:
        return new CCTrigger();
    case 2:
        return new CCTriggerTrap();
    case 1:
        return new CCTriggerAreaTransition();
    case 3:
        return new CCTriggerAudioReverb();
    case 4:
        return new CCTriggerAudioVolume();
    case 5:
        return new CCTriggerAudioMusicVolume();
    default:
        return new CCTrigger();
    }
}

// From src/World/0x00799010_CCTrigger_GetBoundingBox.cpp
// FUNCTION: 0x00799010
void CCTrigger::GetBoundingBox(float* minX, float* minY, float* maxX, float* maxY)
{
    if (this->minX == this->maxX && this->minY == this->maxY) {
        Math::Vector4f* pVVar1 = this->points;
        this->minX = pVVar1->x;
        this->minY = pVVar1->y;
        this->maxX = pVVar1->x;
        this->maxY = pVVar1->y;
        Math::Vector4f* pVVar2;
        for (int i = 1; i < this->pointCount; ++i) {
            pVVar2 = pVVar1 + i;
            if (pVVar2->x < this->minX) {
                this->minX = pVVar2->x;
            }
            if (pVVar2->y < this->minY) {
                this->minY = pVVar2->y;
            }
            if (pVVar2->x > this->maxX) {
                this->maxX = pVVar2->x;
            }
            if (pVVar2->y > this->maxY) {
                this->maxY = pVVar2->y;
            }
        }
    }
    *minX = this->minX;
    *minY = this->minY;
    *maxX = this->maxX;
    *maxY = this->maxY;
}

// From src/World/0x0079AF20_CCTrigger_GetDataClass.cpp
// FUNCTION: 0x0079AF20
int CCTrigger::GetDataClass()
{
    return s_saveTemplate;
}

// From src/World/0x0079BA40_CCTrigger_RegisterSaveStruct.cpp
// FUNCTION: 0x0079BA40
void CCTrigger::RegisterSaveStruct(void* registry)
{
    Gff4::Template b(0x52475254);
    DefineSaveStruct(&b, registry);
    s_saveTemplate = ((Gff4::RootedFile*)registry)->AddTemplate(&b);
}

// From src/World/0x00799130_CCTrigger_ContainsPoint.cpp
// FUNCTION: 0x00799130
int CCTrigger::ContainsPoint(const float* point)
{
    int crossings = 0;
    int i = 0;
    if (outlineCount > 0) {
        Math::Vector4f* vertices = points;
        do {
            unsigned a = outlineIndices[i];
            unsigned b = outlineIndices[i != outlineCount - 1 ? i + 1 : 0];
            if (points[b].x != points[a].x) {
                float slope = (points[b].y - points[a].y) / (points[b].x - points[a].x);
                float yAt = points[a].y - (points[a].x - point[0]) * slope;
                float px = point[0];
                if (yAt > point[1]) {
                    if (Abs(points[b].y - points[a].y) > Abs(points[b].x - points[a].x)) {
                        if (points[b].y > points[a].y) {
                            if (points[a].y <= yAt && points[b].y > yAt)
                                ++crossings;
                        } else if (points[a].y > points[b].y) {
                            if (points[b].y < yAt && points[a].y >= yAt)
                                ++crossings;
                        }
                    } else {
                        if (points[b].x > points[a].x) {
                            if (px >= points[a].x && points[b].x > px)
                                ++crossings;
                        } else if (points[a].x > points[b].x) {
                            if (px > points[b].x && points[a].x >= px)
                                ++crossings;
                        }
                    }
                }
            }
            if (points[b].x == point[0] && (points[b].y > point[1] || points[a].y >= point[1]))
                ++crossings;
            ++i;
        } while (i < outlineCount);
    }
    return crossings % 2 == 1;
}

// From src/World/0x0079ADD0_CCTrigger_CCTrigger.cpp
// FUNCTION: 0x0079ADD0
CCTrigger::~CCTrigger()
{
    g_clientExoApp->aiMaster->ClearAILevel(this);
    CCModule* m = g_clientExoApp->GetModule();
    if (m != 0) {
        m->RemoveNamedSlot(&this->tagText, CGameObject_data.Get());
    }
    if (this->GetArea() != 0) {
        this->RemoveFromArea();
    }
    CCObject::ReleaseAnimation();
    if (this->points != 0) {
        ::operator delete(this->points);
        this->points = 0;
    }
    if (this->outlineIndices != 0) {
        ::operator delete(this->outlineIndices);
        this->outlineIndices = 0;
    }
    g_clientExoApp->aiMaster->ClearAILevel(this);
}

// From src/World/0x0079B840_CCTrigger_DefineSaveStruct.cpp
// FUNCTION: 0x0079B840
void CCTrigger::DefineSaveStruct(void* templ, void* registry)
{
    CCObject::SaveSchema_IdTagPosition(templ, (int)registry);
    CCObject::SaveSchema_Orientation(templ, (int)registry);
    CCObject::SaveSchema_TemplateResRef(templ, (int)registry);
    CCObject::SaveSchema_Active(templ, (int)registry);
    SaveSchema::AddObjectEventScriptField(templ, registry);
    SaveSchema::AddCommandListAndActionQueueFields((Gff4::Template*)templ, registry);
    CCObject::SaveSchema_ScriptVarTable(templ, (int)registry);
    typedef void (Gff4::Template::*FieldMethod)(unsigned int, Gff4::FieldType);
    typedef void (Gff4::Template::*SaveFieldMethod)(unsigned int, Gff4::FieldType);
    SaveFieldMethod addField = reinterpret_cast<SaveFieldMethod>(static_cast<FieldMethod>(&Gff4::Template::AddField));
    (((Gff4::Template*)templ)->*addField)(0x3ef0, Gff4::FieldType(5));
    (((Gff4::Template*)templ)->*addField)(0x3ee5, Gff4::FieldType(0x8000000a));
}
