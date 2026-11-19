// Candidate for 0x0051C580 Gui_Get2DACellAsString.

class ScriptBackend {
public:
    void ForScript_IntToString(int v);
    void ForScript_FloatToString(float v);
};

class GuiTable {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0A();
    virtual void vf0B();
    virtual void vf0C(int row, int column, ScriptBackend* out);
    virtual void vf0D(int row, int column, float* v);
    virtual void vf0E(int row, int column, int* v);
    virtual void vf0F(int row, int column, unsigned char* v);
    virtual void vf10(int row, int column, ScriptBackend* out);
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15(int row, int column, int* type);
};

// FUNCTION: 0x0051C580
void Gui_Get2DACellAsString(GuiTable* table, ScriptBackend* out, int row, int column)
{
    int type = -1;
    table->vf15(row, column, &type);
    if (type == 1) {
        int v = 0;
        table->vf0E(row, column, &v);
        out->ForScript_IntToString(v);
        return;
    }
    if (type == 2) {
        float f = 0.0f;
        table->vf0D(row, column, &f);
        out->ForScript_FloatToString(f);
        return;
    }
    if (type == 3) {
        unsigned char b = 0;
        table->vf0F(row, column, &b);
        out->ForScript_IntToString(b != 0);
        return;
    }
    if (type == 0 || type == 4) {
        table->vf0C(row, column, out);
    }
}
