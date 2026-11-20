struct Inner { void FUN_00A1A920(int); };
struct SourceObject { int FUN_00A09010(int* out); };
struct FaceFXObject {
    char pad0[0x0c];
    Inner inner;
    int FUN_00A1AB50(SourceObject* source);
};
// Forwards a value to a helper and stores its result through an output pointer.
// FUNCTION: 0x00A1AB50
int FaceFXObject::FUN_00A1AB50(SourceObject* source) {
    int local = -1;
    int result = source->FUN_00A09010(&local);
    inner.FUN_00A1A920(result);
    return local;
}

