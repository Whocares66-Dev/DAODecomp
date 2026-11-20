bool FUN_00436E80();
struct FeslInterface {
    virtual void unused();
    virtual int count();
    virtual int find(const char*);
};
struct FeslObject {
    int pad[28];
    FeslInterface interfaceObject;
    void FUN_0043B6F0();
    int FUN_0043B950(const char*);
};
// Checks the string and queries the embedded interface, initializing it if necessary.
// FUNCTION: 0x0043B950
int FeslObject::FUN_0043B950(const char* s) {
    if (s && *s && FUN_00436E80()) {
        if (interfaceObject.count() <= 0) FUN_0043B6F0();
        return interfaceObject.find(s);
    }
    return 0;
}
