namespace std {
    class wstring {
    public:
        int pad[7];
        wstring(const char* text);
        ~wstring();
    };
}

class Stub {
public:
    bool GetByte_0xC();
};

namespace GUI {
    class GUISystem {
    public:
        void SetDefaultCursorName(const std::wstring& name);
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
        void SetDefaultCursorName(const std::wstring& name);
    };
}

// FUNCTION: 0x0060BBC0
void GUI::DragonAgeGUISystem::SetDefaultCursorName(const std::wstring& name)
{
    if (unk194.GetByte_0xC()) {
        std::wstring hand("hand2");
        ((GUISystem*)this)->SetDefaultCursorName(hand);
        return;
    }
    ((GUISystem*)this)->SetDefaultCursorName(name);
}
