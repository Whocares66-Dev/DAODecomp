// The original translation unit of the object 0x0079AF50..0x0079B440 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "CCTriggerAudioReverb.h"
#include "CCArea.h"
#include "CClientExoApp.h"
#include "SoundManager.h"
#include "ECStack.h"
#include "Gff4/RootedFile.h"
#include "Gff4/Template.h"
#include <list>
#pragma hdrstop

// The executable calls these out of line.
template __declspec(noinline) std::pair<std::list<unsigned int>::iterator, bool>::pair();

template __declspec(noinline) void std::list<unsigned int>::push_back(const unsigned int &value);

static __forceinline void ReverbFromTrigger(CCTriggerAudioReverb *t)
{
    ECBase::ECString s;
    s = t->reverbString;
    SoundManager::Get()->SetReverbPreset(s, 0.0f, -1.0f);
}

#include "CCTriggerAreaTransition.h"
#include "CCTriggerAudioMusicVolume.h"
#include "CCTriggerAudioVolume.h"
#include "CCTriggerTrap.h"
#include "Math/Vector4f.h"
#include "Math/Vector3f.h"
#include "CCTrigger.h"
#include "Gff4/BlockRef.h"
#include <math.h>
#include <xmmintrin.h>
#include <string>
#include <vector>
#include "CCObject.h"
#include "CCCreature.h"
#include "AIMaster.h"
#include "CCModule.h"
#include "CScriptEvent.h"
#include "ObjectTimer.h"
#include "Clock.h"
#include "ResRef.h"
#include "CResRef.h"
#include "CResGFF.h"
#include "CExoGFF.h"

__forceinline float Abs(float v)
{
    return (float)fabs(v);
}

namespace SaveSchema
{
void __cdecl AddObjectEventScriptField(void *builder, void *arg);

void __cdecl AddCommandListAndActionQueueFields(Gff4::Template *builder, void *arg);

} // namespace SaveSchema

extern const unsigned char DAT_00B593FE;

// The default arguments are distinct temporaries with their own lifetimes (Load
// 0x0079A1D0).

// By-value construction preserves the temporary and its cleanup at the
// assignment.

#include <windows.h>
#include "SmartData/Attribute.h"
#include "CGameObject.h"

#include "CCSoundObject.h"
#include "CCSoundObjectPannable.h"
#include <intrin.h>
#pragma intrinsic(_WriteBarrier)

// An element of the sound list, or the static default past the end.

static __forceinline float LengthXYZ(const Math::Vector4f &v)
{
    return (float)sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}

static __forceinline float LengthXYZ(__m128 v)
{
    Math::Vector4f t;
    t.v = v;
    return (float)sqrt(t.x * t.x + t.y * t.y + t.z * t.z);
}

#include "ECBase/ECString.h"
#include "Gff4/TypeWord.h"
#include "EffectMatcherVector.h"
#include "EffectList.h"

// FUNCTION: 0x0079A450
void CCTriggerAudioReverb::SaveToStruct(void *blockRef)
{
    CCTrigger::SaveToStruct(blockRef);
    ((Gff4::BlockRef *)blockRef)->SetStringById(0x3eec, &this->reverbString);
}

// FUNCTION: 0x0079AB70
void CCTriggerAudioReverb::OnExit(bool controlled)
{
    if (controlled)
    {
        CCArea *area = GetArea();
        if (area != 0)
        {
            unsigned int v = CGameObject_data.Get();
            area->reverbStack.ListRemoveValue(&v);
            ECBase::ECList<unsigned int>::Cursor it;
            static_cast<ECStack<unsigned int> *>(static_cast<ECBase::ECList<unsigned int> *>(&area->reverbStack))
                ->Top(&it);
            if (it.second)
            {
                unsigned int *p = area->reverbStack.DerefValidListIterator(&it);
                unsigned int id = *p;
                CCTriggerAudioReverb *t = static_cast<CCTriggerAudioReverb *>(g_clientExoApp->GetTriggerById(id));
                if (t != 0)
                {
                    ReverbFromTrigger(t);
                }
            }
            else
            {
                area->ApplyReverbPreset(-1.0f);
            }
        }
        else
        {
            SoundManager::Get()->SetReverbPreset(L"", 0.0f, -1.0f);
        }
    }
}

// FUNCTION: 0x0079AF50
CCTriggerAudioReverb::~CCTriggerAudioReverb()
{
    CCArea *area = this->GetArea();
    if (area != 0)
    {
        unsigned int v = CGameObject_data.Get();
        area->reverbStack.ListRemoveValue(&v);
    }
}

// FUNCTION: 0x0079B010
int CCTriggerAudioReverb::GetDataClass()
{
    return s_dataClass;
}

// FUNCTION: 0x0079B0B0
CCTrigger::CCTrigger()
    : CCObject(DAT_00B593FE, -1), linkedToFlags(0), autoRemoveKey(0), trapOneShot(1), cursor(0), highlightHeight(0.1f),
      pointCount(0), points(0), outlineCount(0), outlineIndices(0), pad49C(0), creatorId(-1), unk4A4(-1), unk4A8(-1),
      reserved4AC(0), trackedIds4B0(0), minX(0.0f), maxX(0.0f), minY(0.0f), maxY(0.0f), reserved4D0(0)
{
    cachedQueryX = 0.0f;
    cachedQueryY = 0.0f;
    cachedQueryZ = 0.0f;
    cachedNearestX = 0.0f;
    cachedNearestY = 0.0f;
    cachedNearestZ = 0.0f;
    *(volatile int *)&spawnHandled = 0;
    g_clientExoApp->aiMaster->SetAILevel(this, 0);
}

// From src/World/0x0079B230_CCTriggerTrap_CCTriggerTrap.cpp
// FUNCTION: 0x0079B230
CCTriggerTrap::CCTriggerTrap()
{
    trapDetectable = 1;
    trapDisarmable = 1;
    trapDetection = 0;
    trapDisarm = 0;
    trapOwnerId = -1;
}

// From src/World/0x0079B290_CCTriggerTrap_GetDataClass.cpp
// FUNCTION: 0x0079B290
int CCTriggerTrap::GetDataClass()
{
    return s_saveTemplate;
}

// From src/World/0x0079B2C0_CCTriggerAreaTransition_CCTriggerAreaTransition.cpp
// FUNCTION: 0x0079B2C0
CCTriggerAreaTransition::CCTriggerAreaTransition()
{
    this->loadScreenId = 0;
}

// From src/World/0x0079B300_CCTriggerAreaTransition_GetDataClass.cpp
// FUNCTION: 0x0079B300
int CCTriggerAreaTransition::GetDataClass()
{
    return s_saveTemplate;
}

// FUNCTION: 0x0079B340
CCTriggerAudioReverb::CCTriggerAudioReverb()
{
    priority = 0;
}

// FUNCTION: 0x0079B3D0
void CCTriggerAudioReverb::OnEnter(bool controlled)
{
    if (controlled)
    {
        float time = -1.0f;
        float unused = 0.0f;
        SoundManager::Get()->SetReverbPreset(this->reverbString, unused, time);
        CCArea *area = this->GetArea();
        if (area != 0)
        {
            unsigned int v = this->CGameObject_data.Get();
            area->reverbStack.push_back(v);
        }
    }
}

int CCTriggerAudioReverb::s_dataClass;
