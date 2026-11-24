#include "ECBase/ECString.h"


class Stub {
public:
    bool GetByte_0xC();
};

namespace GUI {
    class GUISystem {
    public:
        void SetDefaultCursorName(const ECBase::ECString& name);
    };

    class DragonAgeGUISystem {
    public:
        virtual void* GetClassInfo();
        virtual void* Clone();
        virtual void RegisterClass();
        virtual void RegisterMessageHandlers();
        virtual ~DragonAgeGUISystem();
        char pad0[0x190];
        Stub unk194;
        void SetDefaultCursorName(const ECBase::ECString& name);
    };
}

// FUNCTION: 0x0060BBC0
void GUI::DragonAgeGUISystem::SetDefaultCursorName(const ECBase::ECString& name)
{
    if (unk194.GetByte_0xC()) {
        ((GUISystem*)this)->SetDefaultCursorName("hand2");
        return;
    }
    ((GUISystem*)this)->SetDefaultCursorName(name);
}
