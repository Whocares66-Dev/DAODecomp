#include <windows.h>
#define STDWSTRING_GS_BUFFER
#include <PopupData.h>

namespace ECBase { namespace ECString {
void __cdecl Format(void* dest, const wchar_t* format, ...);
} }
class C2DASource {
public:
    virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3(); virtual void vf4();
    virtual void vf5(); virtual void vf6(); virtual void vf7(); virtual void vf8(); virtual void vf9();
    virtual bool GetIntByRowId(int row, unsigned int columnId, unsigned int& value);
};
class GdaStore { public: C2DASource* FindTable(unsigned int tableId); };
class CRules { public: int unk0; GdaStore* gdaStore; };
namespace GUI { class DragonAgeGUISystem { public: bool ShowPopup(void*); }; }
class CClientExoApp { public: int pad0[0x158 / 4]; GUI::DragonAgeGUISystem* guiSystem; };
class CVirtualMachine { public: int StackPopInteger(int*); int StackPopObject(int*); };
extern CVirtualMachine* g_pVirtualMachine;
extern CRules* g_rules;
extern CClientExoApp* g_clientExoApp;
class ScriptCommand { public: int SHOWPOPUP(int, int); };

// FUNCTION: 0x00663810
int ScriptCommand::SHOWPOPUP(int, int argc)
{
    int args[5];
    if (g_pVirtualMachine->StackPopInteger(&args[4]) == 0) return -639;
    if (g_pVirtualMachine->StackPopInteger(&args[0]) == 0) return -639;
    if (g_pVirtualMachine->StackPopObject(&args[3]) == 0) return -639;
    args[2] = 0;
    if (argc >= 4 && g_pVirtualMachine->StackPopInteger(&args[2]) == 0) return -639;
    args[1] = 0;
    if (argc >= 5 && g_pVirtualMachine->StackPopInteger(&args[1]) == 0) return -639;
    if (args[0] != 0) {
        C2DASource* table = g_rules->gdaStore->FindTable(0xcf);
        if (table != 0) {
            PopupData popup;
            popup.first.SetStringId(args[4]);
            *(bool*)&popup.pad138 = args[2] != 0;
            popup.tail13c.SetStringId(args[1]);
            unsigned out = 0;
            bool ok = table->GetIntByRowId(args[0], 0x335f4422, out);
            popup.locs28[0].SetStringId(out);
            ok = ok & table->GetIntByRowId(args[0], 0x187217e1, out);
            popup.locs28[1].SetStringId(out);
            ok = ok & table->GetIntByRowId(args[0], 0x16926a0, out);
            popup.locs28[2].SetStringId(out);
            ok = ok & table->GetIntByRowId(args[0], 0x4e28b067, out);
            popup.locs28[3].SetStringId(out);
            if (ok) {
                std::wstring s;
                int i = 0;
                std::wstring* p = popup.slots;
                do {
                    ECBase::ECString::Format(&s, L"GUIPopupLayer.ScriptDialogResult %d %d %d", args[0], i + 1, args[3]);
                    *p = s;
                    p = p + 1;
                    ++i;
                } while (i < 4);
            }
            GUI::DragonAgeGUISystem* gui = g_clientExoApp->guiSystem;
            if (gui != 0)
                gui->ShowPopup(&popup);
        }
    }
    return 0;
}
