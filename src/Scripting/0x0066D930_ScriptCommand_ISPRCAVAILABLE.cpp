#include <windows.h>

struct AddInManager {
    int unk0;
    int first;
    int last;
};

struct OnlineFeatures {
    char pad0[0x6d1c];
    int* list;
};

class EclipseGame {
public:
    static EclipseGame* Get();
    static EclipseGame* Stub_Get_Thunk();
    void* GetAddInManager();
    OnlineFeatures* GetOnlineFeatures();
};

class CVirtualMachine {
public:
    int StackPushInteger(int value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ScriptCommand {
public:
    int ISPRCAVAILABLE(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x0066D930
int ScriptCommand::ISPRCAVAILABLE(int, int)
{
    int esi = 0;
    if (EclipseGame::Get() != 0) {
        if (EclipseGame::Stub_Get_Thunk() != 0) {
            EclipseGame* g = EclipseGame::Get();
            AddInManager* mgr = (AddInManager*)g->GetAddInManager();
            int addCount;
            if (mgr->first == 0)
                addCount = 0;
            else
                addCount = (mgr->last - mgr->first) / 0x2a4;
            bool addOk = addCount > 0;
            bool featOk = false;
            OnlineFeatures* f = EclipseGame::Stub_Get_Thunk()->GetOnlineFeatures();
            int* list = f->list;
            if (list != 0) {
                int n;
                if (((int*)list)[1] == 0)
                    n = 0;
                else
                    n = (((int*)list)[2] - ((int*)list)[1]) / 0x1d0;
                featOk = n > 0;
            }
            if (addOk || featOk)
                esi = 1;
            else
                esi = 0;
        }
    }
    int r = g_pVirtualMachine->StackPushInteger(esi);
    return r != 0 ? 0 : -638;
}
