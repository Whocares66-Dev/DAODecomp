#include "CCTriggerAudioReverb.h"
#include "CCArea.h"
#include "CClientExoApp.h"
#include "SoundManager.h"
#include "ECStack.h"
#include "Gff4/RootedFile.h"
#include "Gff4/Template.h"
#include <list>

// The executable calls these out of line.
template __declspec(noinline) std::pair<std::list<unsigned int>::iterator, bool>::pair();
template __declspec(noinline) void std::list<unsigned int>::push_back(const unsigned int &value);

static __forceinline void ReverbFromTrigger(CCTriggerAudioReverb *t)
{
    ECBase::ECString s;
    s = t->reverbString;
    SoundManager::Get()->SetReverbPreset(s, 0.0f, -1.0f);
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
            reinterpret_cast<ECStack<unsigned int> *>(&area->reverbStack)->Top(&it);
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

// FUNCTION: 0x0079BBF0
void __cdecl CCTriggerAudioReverb::RegisterSaveStruct(void *registry)
{
    Gff4::Template buf(0x52415254);
    CCTriggerAudioReverb::DefineSaveStruct(&buf, registry);
    CCTriggerAudioReverb::s_dataClass = ((Gff4::RootedFile *)registry)->AddTemplate(&buf);
}

int CCTriggerAudioReverb::s_dataClass;
