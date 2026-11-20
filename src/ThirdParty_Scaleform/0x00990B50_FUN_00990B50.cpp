class ScaleformObj { public: int pad[0x53]; unsigned char pad14c, flags14d, flags14e; void FUN_00990B50(); };
// FUNCTION: 0x00990B50
void ScaleformObj::FUN_00990B50() {
    if ((flags14d & 2) == 0) {
        flags14d = flags14d | 2;
        flags14e = flags14e | 2;
    }
}
