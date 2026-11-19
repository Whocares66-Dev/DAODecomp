// Candidate for 0x0074CA80 CCPlaceable::UpdateInteractionMarker.

namespace GUI {
class GUIFloatyLayer {
public:
    unsigned int AddFloaty(void* owner, int kind);
    void RemoveFloaty(unsigned int* floatyId);
};
}

class FloatyLayer {
public:
    static GUI::GUIFloatyLayer* Get();
};

class SEffectsHolder {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual unsigned char IsActive();
};

// keeps its own CCPlaceable: C2621 member 'CCPlaceable::effects' of union 'CCPlaceable::<unnamed-tag>' has copy constructor
class CCPlaceable {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();
    virtual void vfE0();
    virtual void vfE4();
    virtual void vfE8();
    virtual void vfEC();
    virtual void vfF0();
    virtual void vfF4();
    virtual void vfF8();
    virtual void vfFC();
    virtual void vf100();
    virtual void vf104();
    virtual void vf108();
    virtual void vf10C();
    virtual void vf110();
    virtual void vf114();
    virtual void vf118();
    virtual void vf11C();
    virtual void vf120();
    virtual void vf124();
    virtual void vf128();
    virtual void vf12C();
    virtual void vf130();
    virtual void vf134();
    virtual void vf138();
    virtual void vf13C();
    virtual void vf140();
    virtual void vf144();
    virtual void vf148();
    virtual void vf14C();
    virtual void vf150();
    virtual void vf154();
    virtual void vf158();
    virtual void vf15C();
    virtual void vf160();
    virtual void vf164();
    virtual void vf168();
    virtual void vf16C();
    virtual void vf170();
    virtual void vf174();
    virtual void vf178();
    virtual void vf17C();
    virtual void vf180();
    virtual void vf184();
    virtual void vf188();
    virtual void vf18C();
    virtual void vf190();
    virtual void vf194();
    virtual void vf198();
    virtual bool CanGlow();              // 0x19C
    virtual bool IsWithinCameraRange();  // 0x1A0
    virtual bool IsRoomInView();         // 0x1A4
    virtual void UpdateInteractionMarker(bool force, bool highlightHeld);  // 0x1A8

    char pad0[0x70 - 4];
    SEffectsHolder effects;
    char pad1[0x1AC - 0x74];
    unsigned char visible;
    char pad2[0x421 - 0x1AD];
    unsigned char deactivationPending;
    char pad3[0x42C - 0x422];
    unsigned char interactive;
    unsigned char highlighted;
    char pad4[0x638 - 0x42E];
    unsigned char baseType;
    char pad5[0x6C4 - 0x639];
    unsigned int interactionMarker;
};

// FUNCTION: 0x0074CA80
void CCPlaceable::UpdateInteractionMarker(bool force, bool highlightHeld)
{
    if ((highlightHeld || highlighted != 0) && CanGlow() && IsWithinCameraRange()
        && interactive != 0 && baseType != 1 && effects.IsActive() && deactivationPending == 0
        && visible != 0) {
        if (interactionMarker != 0)
            return;
        interactionMarker = FloatyLayer::Get()->AddFloaty(this, 1);
        return;
    }
    if (interactionMarker != 0) {
        FloatyLayer::Get()->RemoveFloaty((unsigned int*)interactionMarker);
        interactionMarker = 0;
    }
}
