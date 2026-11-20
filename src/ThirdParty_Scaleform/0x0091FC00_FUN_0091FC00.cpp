struct EventData {
    int unk0;
    int unk4;
    short unk8;
    char unkA, unkB, unkC, unkD;
};
class GFxCharacter {
public:    virtual void vf0();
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
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void HandleEvent(EventData*);
    void FUN_0091FC00();
};
// Dispatches an initialized event to the character's virtual handler.
// FUNCTION: 0x0091FC00
void GFxCharacter::FUN_0091FC00() {
    EventData event;
    event.unk4 = 0;
    event.unk8 = 0;
    event.unkA = 0;
    event.unkC = 0;
    event.unkD = 0;
    event.unk0 = 1;
    event.unkB = -1;
    HandleEvent(&event);
}
