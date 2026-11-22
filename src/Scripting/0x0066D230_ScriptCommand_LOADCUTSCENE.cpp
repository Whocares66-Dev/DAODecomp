// Keep the SDK declarations distinct from the compiler intrinsics.
#define _interlockedbittestandset sdk_interlockedbittestandset
#define _interlockedbittestandreset sdk_interlockedbittestandreset
#include "Resources.h"  // verified class header (tools/adopt.py)
#undef _interlockedbittestandreset
#undef _interlockedbittestandset
#include "Gff4/ImageView.h"  // verified class header (tools/adopt.py)
// StructReader carries older declarations of these shared types.
#define wstring ReaderWString
#define ImageView ReaderImageView
#include "Gff4/StructReader.h"  // verified class header (tools/adopt.py)
#undef ImageView
#undef wstring
#include "ScriptArray.h"  // verified class header (tools/adopt.py)
// Supply the missing method declaration without changing the player's layout.
#define unk94 unk94; bool BindObjectIdToActorByTag(std::wstring* tag, int objectId, bool putBack)
#include "GameModeCutsceneData.h"  // verified class header (tools/adopt.py)
#undef unk94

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

class GameModeController {
public:
    void SetGameMode(int mode, int flag, void* data);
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
        reader->image = (Gff4::ReaderImageView*)res.Data();
        reader->imageSize = size;
        if ((unsigned char)reader->HasGff4Header()) {
            if (*((char*)EclipseGame::Get() + 0x208) != 0) {
                Gff4::ImageView* view = (Gff4::ImageView*)buf;
                Gff4::StructReader* root = (Gff4::StructReader*)((char*)buf + 8);
                view->GetRootStructReader(root);
                void* dflt = 0;
                const wchar_t* s = (const wchar_t*)root->ReadStringById(0x1389, &dflt);
                std::wstring text(s);
                if (text.size != 0)
                    g_pVirtualMachine->RunScript(&text, -1, 0, -1);
            } else {
                GameModeCutsceneData* cd = (GameModeCutsceneData*)GameModeCutsceneData::Create(&copy);
                if (cd != 0) {
                    (*(GameModeController**)((char*)g_clientExoApp + 0x114))->SetGameMode(5, 1, cd);
                    unsigned int n = arrays[0]->Size();
                    ECBase::ECDynArray<std::wstring*>* strs = (ECBase::ECDynArray<std::wstring*>*)arrays[0]->GetStringVector();
                    Core* objs = (Core*)arrays[1]->GetObjectVector();
                    for (unsigned int i = 0; i < n; ++i) {
                        std::wstring s(*(*strs->At(i)));
                        int id = *objs->VectorAt(i);
                        CutscenePlayer* player = cd->player4;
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





