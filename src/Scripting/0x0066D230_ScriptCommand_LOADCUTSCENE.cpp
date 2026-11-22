#include <windows.h>
#include "Gff4/ImageView.h"  // verified class header (tools/adopt.py)

namespace std {
class wstring {
public:
    wchar_t pad[10];
    int size;
    int pad2;
    wstring();
    wstring(const wchar_t* s);
    wstring(const wstring& o);
    ~wstring();
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    T* At(unsigned int index);
};
}

class Core {
public:
    int* VectorAt(unsigned int index);
};

class ScriptArray {
public:
    unsigned int Size();
    ECBase::ECDynArray<std::wstring*>* GetStringVector();
    Core* GetObjectVector();
    ~ScriptArray();
};

void __cdecl operator_delete(void* p);

class Resources {
public:
    void* resource;
    static Resources Find(std::wstring* name, int type);
    int Size();
    void* Data();
    void Release();
    ~Resources() { Release(); }
};

namespace Gff4 {

class StructReader {
public:
    void* data;
    int size;
    bool HasGff4Header();
    void* ReadStringById(unsigned int id, void* defaultString);
};
}

class CutscenePlayer {
public:
    bool BindObjectIdToActorByTag(std::wstring* tag, int objectId, bool putBack);
};

class GameModeCutsceneData {
public:
    int unk0;
    CutscenePlayer* player;
    static GameModeCutsceneData* Create(std::wstring* name);
};

class GameModeController {
public:
    void SetGameMode(int mode, int flag, void* data);
};

class CClientExoApp {
public:
    char pad0[0x114];
    GameModeController* gameModeController;
};

class EclipseGame {
public:
    char pad0[0x208];
    char unk208;
    static EclipseGame* Get();
};

class CVirtualMachine {
public:
    int StackPopResource(std::wstring* out);
    int StackPopObject(int* out);
    int StackPopInteger(int* out);
    int StackPopArray(ScriptArray** out);
    void RunScript(std::wstring* name, int a, int b, int c);
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;
extern int DAT_00AF046C;

class ScriptCommand {
public:
    int LOADCUTSCENE(int, int);
};

// FUNCTION: 0x0066D230
int ScriptCommand::LOADCUTSCENE(int, int)
{
    std::wstring name;
    int args[3];
    args[2] = -1;
    args[1] = 1;
    ScriptArray* arrays[2];
    arrays[0] = 0;
    arrays[1] = 0;
    args[0] = 0;
    int buf[6];
    if (g_pVirtualMachine->StackPopResource(&name) == 0)
        return -639;
    std::wstring copy(name);
    if (g_pVirtualMachine->StackPopObject(&args[2]) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&args[1]) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopArray(&arrays[0]) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopArray(&arrays[1]) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&args[0]) == 0)
        return -639;

    Resources res = Resources::Find(&copy, DAT_00AF046C);
    if (res.resource == 0)
        return 0;
    {
        int size = res.Size();
        Gff4::StructReader* reader = (Gff4::StructReader*)buf;
        reader->data = res.Data();
        reader->size = size;
        if (reader->HasGff4Header()) {
            if (EclipseGame::Get()->unk208 != 0) {
                Gff4::ImageView* view = (Gff4::ImageView*)buf;
                Gff4::StructReader* root = (Gff4::StructReader*)((char*)buf + 8);
                view->GetRootStructReader(root);
                void* dflt = 0;
                const wchar_t* s = (const wchar_t*)root->ReadStringById(0x1389, &dflt);
                std::wstring text(s);
                if (text.size != 0)
                    g_pVirtualMachine->RunScript(&text, -1, 0, -1);
            } else {
                GameModeCutsceneData* cd = GameModeCutsceneData::Create(&copy);
                if (cd != 0) {
                    g_clientExoApp->gameModeController->SetGameMode(5, 1, cd);
                    unsigned int n = arrays[0]->Size();
                    ECBase::ECDynArray<std::wstring*>* strs = arrays[0]->GetStringVector();
                    Core* objs = arrays[1]->GetObjectVector();
                    for (unsigned int i = 0; i < n; ++i) {
                        std::wstring s(*(*strs->At(i)));
                        int id = *objs->VectorAt(i);
                        CutscenePlayer* player = cd->player;
                        player->BindObjectIdToActorByTag(&s, id, true);
                    }


                }

            }
            delete arrays[0];
            delete arrays[1];
        }
    }

    return 0;
}





