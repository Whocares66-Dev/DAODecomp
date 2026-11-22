int __cdecl _iswspace(unsigned int);
struct ParserState {
    unsigned short* unk0;
    unsigned short* unk4;
    unsigned short* unk8;
    unsigned int unkC;
    char unk10;
    void FUN_009866A0();
};
struct Buffer { void Append(const void*, unsigned int); };
struct FUN_00985840_Class { void Append(unsigned int); };
struct Parser {
    int unk0;
    ParserState state;
    void* unk18;
    unsigned int unk1C;
    unsigned int unk20;
    char unk24;
    void FUN_00987300();
    int FUN_00989570(unsigned short**, unsigned int*);
};

// Reads text from the input stream, buffering decoded characters when needed.
// FUNCTION: 0x00989570
int Parser::FUN_00989570(unsigned short** out, unsigned int* length) {
    if (unk0 == 3) {
        *out = state.unk0;
        *length = 0;
        ParserState* p = &state;
        char old = p->unk10;
        bool buffered = false;
        p->unk10 = 1;
        if (!old && *p->unk0 == '&') p->FUN_009866A0();
        if (p->unk0 < p->unk8) {
            do {
                unsigned int c = state.unkC;
                if (c == '<' && (!p->unk10 || **(unsigned short* volatile*)&p->unk0 != '&')) break;
                if (_iswspace(c) && unk24) {
                    if (!buffered) {
                        unk20 = 0;
                        ((Buffer*)this)->Append(*out, *length);
                        buffered = true;
                    }
                    ((FUN_00985840_Class*)this)->Append(' ');
                    FUN_00987300();
                } else {
                    if (p->unk10 && *p->unk0 == '&') {
                        if (!buffered) {
                            unk20 = 0;
                            ((Buffer*)this)->Append(*out, *length);
                            buffered = true;
                        }
                        ((FUN_00985840_Class*)this)->Append(state.unkC);
                    } else {
                        if (buffered) ((Buffer*)this)->Append(*(unsigned short* volatile*)&p->unk0, p->unk4 - p->unk0);
                        else *length += p->unk4 - p->unk0;
                    }
                    p->unk0 = p->unk4;
                    if (p->unk10 && *p->unk0 == '&') p->FUN_009866A0();
                    else if (p->unk0 < p->unk8) {
                        p->unkC = *p->unk0;
                        p->unk4 = p->unk0 + 1;
                    }
                }
            } while (p->unk0 < p->unk8);
            if (buffered) {
                *out = (unsigned short*)unk18;
                *length = unk20;
            }
        }
        unsigned short* current = state.unk0;
        if (current < p->unk8 && (state.unkC != '<' || (p->unk10 && *p->unk0 == '&'))) {
            unk0 = 1;
        } else {
            unk0 |= 0x8000;
        }
        state.unk10 = 0;
    }
    return unk0 != 1;
}
