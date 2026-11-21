#include <intrin.h>
struct ParserState {
    unsigned short* unk0;
    unsigned short* unk4;
    unsigned short* unk8;
    unsigned int unkC;
    char unk10;
    void FUN_009866A0();
};
struct Parser {
    int unk0;
    ParserState state;
    void FUN_00987300();
    void FUN_00987410();
    void FUN_00987570(void*, void*);
    bool FUN_009891C0(void*, void*);
};
// Parses an attribute and advances the input stream.
// FUNCTION: 0x009891C0
bool Parser::FUN_009891C0(void* a, void* b) {
    if (unk0 == 1) return false;
    if (unk0 == 8) FUN_00987410();
    bool result = false;
    if (unk0 == 7) {
        ParserState* p = &state;
        do {
            if (p->unk0 >= p->unk8) break;
            FUN_00987570((void* volatile&)a, b);
            FUN_00987300();
            if (p->unk0 < p->unk8) {
                if (state.unkC == '=') {
                    _ReadWriteBarrier();
                    p->unk0 = p->unk4;
                    if (p->unk10 && *p->unk0 == '&') {
                        p->FUN_009866A0();
                        FUN_00987300();
                        (volatile int&)unk0 = 8;
                        result = true;
                    } else {
                        if (p->unk0 < p->unk8) {
                            p->unkC = *p->unk0;
                            p->unk4 = p->unk0 + 1;
                        }
                        FUN_00987300();
                        (volatile int&)unk0 = 8;
                        result = true;
                    }
                } else FUN_00987410();
            }
        } while (unk0 == 7);
    }
    if (state.unk0 >= state.unk8) unk0 = 1;
    return result;
}



