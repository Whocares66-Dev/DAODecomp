struct FeslObject {
    virtual void slot0();
    virtual int count();
    virtual int lookup(const char*);
};
struct FeslContext {
    char pad[0x60];
    FeslObject object;
    void FUN_0043FB30();
    int FUN_0043FD30(const char*);
};
// Looks up a nonempty string, initializing the object if needed.
// FUNCTION: 0x0043FD30
int FeslContext::FUN_0043FD30(const char* s) {
    if (s && *s) {
        if (object.count() <= 0) FUN_0043FB30();
        return object.lookup(s);
    }
    return 0;
}
