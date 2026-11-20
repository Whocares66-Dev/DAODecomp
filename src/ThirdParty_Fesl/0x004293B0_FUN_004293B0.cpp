extern const char DAT_00AE32BC[];
extern const char DAT_00AE32B8[];
struct Object {
    char pad00[0x18];
    int tag;
    char pad1c[0x0c];
    int version;
    void Initialize();
    void SetValue(const char* key, int value);
};

// Initializes the FESL message fields and stores LID/GID values.\n// FUNCTION: 0x004293B0
void __stdcall FUN_004293B0(Object* object, int lid, int gid) {
    object->Initialize();
    object->tag = 0x5247414d;
    object->version = 3;
    object->SetValue(DAT_00AE32BC, lid);
    object->SetValue(DAT_00AE32B8, gid);
}
