class ScaleformObject {
public:    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void slot28();
    virtual void Release();
};
struct Entry { int unk0; ScaleformObject* unk4;  };
class ScaleformContainer {
public:
    Entry* unk0;
    void FUN_009DB1A0(int);
    void FUN_009DB440(int);
};
// Releases the indexed entry's object, then removes the entry.
// FUNCTION: 0x009DB440
void ScaleformContainer::FUN_009DB440(int index) {
    Entry* e = unk0 + index; ScaleformObject* object = e->unk4; if (e && object) object->Release();
    FUN_009DB1A0(index);
}

