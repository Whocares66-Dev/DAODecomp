struct ObjectView;
struct ObjectListener {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void OnChanged(ObjectView*, unsigned);
};
struct Obj { void Set(int); };
struct ObjectView {
    char pad0[0x18];
    ObjectListener* listener;
    char pad1c[0x10];
    Obj field2c;
    char pad30[0x10];
    unsigned count;
    unsigned FUN_009918A0();
    bool FUN_00991C50(unsigned);
};
// Clamps a value to the allowed maximum, stores it and notifies the listener.
// FUNCTION: 0x00991C50
bool ObjectView::FUN_00991C50(unsigned value)
{
    bool changed = false;
    unsigned max = FUN_009918A0();
    if (value > max) value = max;
    if (count != value) {
        field2c.Set(value);
        ObjectListener* l = listener;
        if (l) l->OnChanged(this, value);
        changed = true;
    }
    return changed;
}
