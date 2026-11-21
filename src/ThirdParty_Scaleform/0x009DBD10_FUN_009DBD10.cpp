template<class T> struct GRect;
struct Interface {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5(GRect<float>* out);
};
struct Object {
    char pad[0x10];
    Interface* unk10;
    bool FUN_009DBC80(bool);
    void FUN_009DBD10(GRect<float>* out);
};
// Flushes pending state, then forwards the bounds output to virtual slot 0x14 on the object at +0x10.
// FUNCTION: 0x009DBD10
void Object::FUN_009DBD10(GRect<float>* out) {
    FUN_009DBC80(1);
    unk10->f5(out);
}
