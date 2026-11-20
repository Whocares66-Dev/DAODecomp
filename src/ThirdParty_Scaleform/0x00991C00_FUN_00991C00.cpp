struct ObjectView;

struct ObjectListener {
    virtual void v0();
    virtual void v1();
    virtual void OnChanged(ObjectView* view, unsigned value);
};

struct DwordField {
    void SetDword_0x28(int value);
};

struct ObjectView {
    char pad0[0x18];
    ObjectListener* listener;
    char pad1c[0x2c - 0x1c];
    DwordField field2c;
    char pad30[0x54 - 0x30];
    unsigned count;
    unsigned FUN_00991880();
    bool FUN_00991C00(unsigned value);
};

// Clamps a count to the allowed maximum, stores it and notifies the listener.
// FUNCTION: 0x00991C00
bool ObjectView::FUN_00991C00(unsigned value)
{
    bool changed = false;
    unsigned max = FUN_00991880();
    if (value > max)
        value = max;
    if (count != value) {
        field2c.SetDword_0x28(value);
        ObjectListener* l = listener;
        if (l)
            l->OnChanged(this, value);
        changed = true;
    }
    return changed;
}
