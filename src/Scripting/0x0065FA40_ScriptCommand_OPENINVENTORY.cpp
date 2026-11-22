// best attempt, score 4 (0 = match), GPT-6.2 Astra (Codex): NAME: 0x0064DC00 GUI::ShowContainerGUIMessage::ForScript_OpenInventory cannot be right because the verified two-argument ShowContainerGUIMessage constructor calls Messages::Message::Message, installs the derived vftable, sets container and canAddItems, and returns this. All 328 bytes match. Score 4 comes solely from the constructor name at relocation +0x100. A force-inlined volatile-reference ID read inside the constructor argument fixed the last scheduling differences.
#include "CCPlaceable.h"
#include "GUI/ShowContainerGUIMessage.h"

namespace Messages {
bool __cdecl Send(const Message& message, void* receiver);
}

class CVirtualMachine {
public:
    int StackPopObject(unsigned int* value);
    int StackPopInteger(int* value);
};

extern CVirtualMachine* g_pVirtualMachine;

class ItemPossessor;

class CCObject {
public:
    virtual ~CCObject();
    virtual void SetId(int unique);
    virtual int vf08();
    virtual int vf0C();
    virtual int vf10();
    virtual int vf14();
    virtual int vf18();
    virtual int vf1C();
    virtual int vf20();
    virtual CCPlaceable* vf24();
    virtual int vf28();
    virtual int vf2C();
    virtual int vf30();
    virtual ItemPossessor* GetItemContainer();
};

class CCCreature;
class CCPlayer;
namespace GUI { class DragonAgeGUISystem; }
class CClientExoApp {
public:
    CCObject* GetObjectById(unsigned int id);
    CCCreature* GetCreatureById(unsigned int id);
    char pad0[0xd0];
    CCPlayer* player;
    char pad1[0x158 - 0xd4];
    GUI::DragonAgeGUISystem* guiSystem;
};

extern CClientExoApp* g_clientExoApp;

class ScriptCommand {
public:
    int OPENINVENTORY(int, int);
};

// Keep the object ID load in the constructor argument evaluation.
__forceinline unsigned ReadObjectId(const volatile unsigned& id)
{
    return id;
}

// FUNCTION: 0x0065FA40
int ScriptCommand::OPENINVENTORY(int, int argc)
{
    unsigned int creature;
    unsigned int container;
    int canAdd = 0;
    if (g_pVirtualMachine->StackPopObject(&container) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopObject(&creature) == 0)
        return -639;
    if (argc > 2 && !g_pVirtualMachine->StackPopInteger(&canAdd))
        return -639;

    CCObject* obj = g_clientExoApp->GetObjectById(container);
    if (!obj || !g_clientExoApp->GetCreatureById(creature) ||
        !g_clientExoApp->player || !obj->GetItemContainer())
        return 0;

    CCPlaceable* placeable = obj->vf24();
    if (placeable != 0)
        placeable->cannotAddItems = (canAdd == 0);

    Messages::Send(GUI::ShowContainerGUIMessage(ReadObjectId(container), canAdd || false),
                   g_clientExoApp->guiSystem);
    return 0;
}
