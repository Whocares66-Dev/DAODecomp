#include "EclipsePrivate/CMusicThemeContent_FMOD.h"
#include "ECResMan/ResMan.h"

extern FMOD::EventSystem* g_fmodEventSystem;
extern ECBase::ECString g_emptyString;

// FUNCTION: 0x005C27A0
bool EclipsePrivate::CMusicThemeContent_FMOD::LoadTheme()
{
    FMOD::EventSystem* __restrict system = g_fmodEventSystem;
    ECBase::PoolCharString projectName = unk4C.ToNarrow();
    const char* projectNameStr = projectName.c_str();
    ECBase::ECString fileName = unk4C + L".fev";
    ECBase::PoolCharString fileNameA = fileName.ToNarrow();
    const char* fileNameStr = fileNameA.c_str();
    ECBase::ECString path(fileName);
    ECResMan::Manager()->ResolveFilePath(&path);

    FMOD::EventProject* project = 0;
    FMOD_RESULT res = system->getProject(projectNameStr, &project);
    if ((res == FMOD_OK && project != unk20) || (path != &unk04)) {
        if (res == FMOD_OK && project != 0) {
            project->release();
            project = 0;
        }
        unk20 = 0;
        unk04 = g_emptyString;
    }

    if (unk20 == 0) {
        project = 0;
        res = system->getProject(projectNameStr, &project);
        if (res != FMOD_OK) {
            res = system->load(fileNameStr, 0, &project);
            if (res != FMOD_OK) {
                unkF4.Assign(L"");
                return false;
            }
            FMOD::EventGroup* precache;
            res = project->getGroup("_stingerprecache", false, &precache);
            if (res == FMOD_OK) {
                precache->loadEventData(FMOD_EVENT_RESOURCE_SAMPLES, FMOD_EVENT_DEFAULT);
            }
            unk20 = project;
            unk04 = path;
        } else {
            unkF4.Assign(L"");
            return false;
        }
    }
    ECBase::PoolCharString groupName = unk68.ToNarrow();
    const char* groupNameStr = groupName.c_str();
    unkA0.Assign(L"");
    res = unk20->getGroup(groupNameStr, false, &unk24);
    if (res != FMOD_OK) {
        unk24 = 0;
        unkF4.Assign(L"");
        return false;
    }

    unkBC = unkF4;
    unkF4.Assign(L"");
    unk128 = 1;

    if (unk2C == 0) {
        if (unk24->getEvent("main", FMOD_EVENT_NONBLOCKING, &unk2C) == FMOD_OK) {
            float val = -60.0f;
            unk2C->setPropertyByIndex(0x22, &val, true);
            unk2C->getPropertyByIndex(3, &unk11C, false);
            unk2C->getPropertyByIndex(0x24, &unk144, true);
            int zero = 0;
            unk2C->setPropertyByIndex(0x24, &zero, true);
        }
    }

    if (unk30 == 0) {
        if (unk24->getEvent("combat", FMOD_EVENT_NONBLOCKING, &unk30) == FMOD_OK) {
            float val = -60.0f;
            unk30->setPropertyByIndex(0x22, &val, true);
            unk30->getPropertyByIndex(0x24, &unk140, true);
            int zero = 0;
            unk30->setPropertyByIndex(0x24, &zero, true);
        }
    }

    res = unk24->getGroup("stingers", true, &unk28);
    if (res == FMOD_OK) {
        if (unk28->getEvent("from_main", FMOD_EVENT_NONBLOCKING, &unk3C) == FMOD_OK) {
            unk3C->setPaused(true);
            if (unk3C->start() != FMOD_OK) {
                unk3C = 0;
            }
        }
        res = unk28->getEvent("to_main", FMOD_EVENT_NONBLOCKING, &unk40);
        if (res == FMOD_OK) {
            unk40->setPaused(true);
            res = unk40->start();
            if (res != FMOD_OK) {
                unk40 = 0;
            }
        }
    }

    SetMusicState(unk124);
    unk148 = 0;
    unk15C = false;
    return true;
}
