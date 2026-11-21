namespace std {
class wstring { public: wstring(); ~wstring(); int pad[7]; };
template<class T> class list { public: T& front(); int unk0, unk4, size; };
}
class LocString { public: LocString(); int pad0[2]; std::wstring text; int pad1; };
class Command { public: LocString GetDisplayName(); std::wstring GetIconName(); };
class CCObject { public: Command* GetCurrentCommand(); };
class TlkAttribute { public:
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void Set(const LocString&);
    int pad0[(0x34 - 4) / 4];
};
class IconAttribute { public:
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void Set(const std::wstring&);
    int pad0[(0x28 - 4) / 4];
};
class CCCreature : public CCObject { public:
    char pad0[0x2cc];
    std::list<unsigned int> commandQueue;
    char pad2[0x654 - 0x2d8];
    TlkAttribute currentAction;
    IconAttribute currentActionIcon;
    TlkAttribute pendingAction;
    IconAttribute pendingActionIcon;
    void RefreshCommandDisplayStrings();
};
// FUNCTION: 0x006AE550
void CCCreature::RefreshCommandDisplayStrings() {
    Command* cmd = GetCurrentCommand();
    if (cmd) {
        currentAction.Set(cmd->GetDisplayName());
        currentActionIcon.Set(cmd->GetIconName());
    } else {
        currentAction.Set(LocString());
        currentActionIcon.Set(std::wstring());
    }
    std::list<unsigned int>* queue = &commandQueue;
    if (queue->size && queue->front()) {
        cmd = (Command*)queue->front();
        if (cmd) {
            pendingAction.Set(cmd->GetDisplayName());
            pendingActionIcon.Set(cmd->GetIconName());
        } else {
            pendingAction.Set(LocString());
            pendingActionIcon.Set(std::wstring());
        }
    } else {
        pendingAction.Set(LocString());
        pendingActionIcon.Set(std::wstring());
    }
}

