struct Parser {
    int state;
    unsigned short* start;
    unsigned short* current;
    unsigned short* end;
    unsigned int ch;
    char entities;
    void FUN_00987570(void*, void*);
    bool FUN_00989500(void*, void*);
};
struct Reader {
    unsigned short* start;
    unsigned short* current;
    unsigned short* end;
    unsigned int ch;
    char entities;
    void FUN_009866A0();
};
// Advances past the closing delimiter after parsing an element.
// FUNCTION: 0x00989500
bool Parser::FUN_00989500(void* a, void* b) {
    bool result = false;
    if (state == 4) {
        FUN_00987570(a, b);
        if (ch == 0x3e) {
            state = 0x8004;
            Reader* r = (Reader*)&start;
            r->start = r->current;
            if (r->entities && *r->current == 0x26) {
                r->FUN_009866A0();
            } else if (r->current < r->end) {
                r->ch = *r->current++;
            }
            result = true;
        }
        else state = 1;
    }
    return result;
}


