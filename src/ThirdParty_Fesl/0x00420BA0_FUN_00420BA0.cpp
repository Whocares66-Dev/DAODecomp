// The declaring class is unknown; keep it unnamed rather than invent a class name.
static struct {
    // Tests whether the indexed byte at offset 0x9c is nonzero.
    // FUNCTION: 0x00420BA0
    int FUN_00420BA0(int index) {
        return 0 < ((unsigned char*)this)[index + 0x9c];
    }
} feslObject;
int EmitFunction(int index) { return feslObject.FUN_00420BA0(index); }
