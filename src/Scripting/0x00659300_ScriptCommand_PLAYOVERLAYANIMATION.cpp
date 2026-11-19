#include <windows.h>

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
    int StackPopInteger(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class CCObject {
public:
    int GetPlayingAnimation();
    void PlayOverlayAnimation(int animId, unsigned char force, float blend);
};

class CClientExoApp {
public:
    CCObject* GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class GdaTables {
public:
    static int GetAnimState(int animId);
};

class ScriptCommand {
public:
    int RANDOM(int, int);
    int SETCONTROLLABLE(int, int);
    int SETROAMRADIUS(int, int);
    int GETITEMMATERIALPROGRESSION(int, int);
    int GETPREVIOUSCOMMAND(int, int);
    int GETBASEITEMTYPE(int, int);
    int GETCURRENTCOMMAND(int, int);
    int CLEARAMBIENTDIALOGS(int, int);
    int GETCOMMANDBYINDEX(int, int);
    int SETWORLDMAPLOCATIONSTATUS(int, int);
    int PLAYOVERLAYANIMATION(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x00659300
int ScriptCommand::PLAYOVERLAYANIMATION(int, int)
{
    unsigned int obj = 0xffffffff;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    int anim = 0;
    if (g_pVirtualMachine->StackPopInteger(&anim) == 0)
        return -639;
    int flag = 0;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return -639;
    CCObject* o = g_clientExoApp->GetObjectById(obj);
    if (o != 0) {
        int state = GdaTables::GetAnimState(o->GetPlayingAnimation());
        if (state != 1)
            o->PlayOverlayAnimation(anim, flag != 0, 5.0f);
    }
    return 0;
}
