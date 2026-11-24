#include "Resources.h"
inline Resources::~Resources() { Release(); }

class ScriptDebugger {
public:
    ~ScriptDebugger();
private:
    char pad0[0x1c];
    ECBase::ECString* unk1C;
    int unk20;
    ECBase::ECString* unk24;
    int* unk28;
    ECBase::ECString** unk2C;
    ECBase::ECString** unk30;
    int funcCount;
    ECBase::ECString* unk38;
    int* starts;
    int* ends;
    int* unk44;
    ECBase::ECString* unk48;
    ECBase::ECString** unk4C;
    int unk50;
    int* unk54;
    int* unk58;
    int* unk5c;
    ECBase::ECString* unk60;
    ECBase::ECString* unk64;
    char pad68[4];
    int* lines;
    int* lineFiles;
    int* lines_74;
    int* unk78;
    char pad7c[4];
    int* flagsA;
    int* unk84;
    int* flagsB;
    int* slots;
    ECBase::ECString* names90;
    ECBase::ECString* types;
    // The array stride and destructor prove 28-byte wstring elements here.
    ECBase::ECString* names;
    ECBase::ECString* unk9c;
    ECBase::ECString name;
    Resources res;
};

// FUNCTION: 0x00A3DDA0
ScriptDebugger::~ScriptDebugger()
{
    if (unk1C != 0) {
        delete[] unk1C;
    }
    if (unk20 > 0) {
        if (unk24 != 0) {
            delete[] unk24;
        }
        if (unk28 != 0) {
            delete[] unk28;
        }
        if (unk2C != 0) {
            for (int i = 0; i < unk20; i++) {
                if (unk2C[i] != 0) {
                    ECBase::ECString* p = unk2C[i];
                    if (p != 0) {
                        delete[] p;
                    }
                    unk2C[i] = 0;
                }
            }
            delete[] unk2C;
        }
        if (unk30 != 0) {
            int i = 0;
            if (0 < unk20) {
                do {
                    if (unk30[i] != 0) {
                        ECBase::ECString* p = unk30[i];
                        if (p != 0) {
                            delete[] p;
                        }
                        unk30[i] = 0;
                    }
                    i++;
                } while (i < unk20);
            }
            delete[] unk30;
        }
        unk20 = 0;
    }
    if (funcCount > 0) {
        if (unk38 != 0) {
            delete[] unk38;
        }
        if (starts != 0) {
            delete[] starts;
        }
        if (ends != 0) {
            delete[] ends;
        }
        if (unk48 != 0) {
            delete[] unk48;
        }
        if (unk44 != 0) {
            delete[] unk44;
        }
        if (unk4C != 0) {
            for (int i = 0; i < funcCount; i++) {
                if (unk4C[i] != 0) {
                    ECBase::ECString* p = unk4C[i];
                    if (p != 0) {
                        delete[] p;
                    }
                    unk4C[i] = 0;
                }
            }
            delete[] unk4C;
        }
        funcCount = 0;
    }
    if (unk54 != 0) {
        delete[] unk54;
    }
    if (unk58 != 0) {
        delete[] unk58;
    }
    if (unk5c != 0) {
        delete[] unk5c;
    }
    if (unk60 != 0) {
        delete[] unk60;
    }
    if (unk64 != 0) {
        delete[] unk64;
    }
    if (lines != 0) {
        delete[] lines;
    }
    if (lineFiles != 0) {
        delete[] lineFiles;
    }
    if (lines_74 != 0) {
        delete[] lines_74;
    }
    if (unk78 != 0) {
        delete[] unk78;
    }
    if (flagsA != 0) {
        delete[] flagsA;
    }
    if (unk84 != 0) {
        delete[] unk84;
    }
    if (flagsB != 0) {
        delete[] flagsB;
    }
    if (slots != 0) {
        delete[] slots;
    }
    if (names90 != 0) {
        delete[] names90;
    }
    if (types != 0) {
        delete[] types;
    }
    if (names != 0) {
        delete[] names;
    }
    if (unk9c != 0) {
        delete[] unk9c;
    }
}

