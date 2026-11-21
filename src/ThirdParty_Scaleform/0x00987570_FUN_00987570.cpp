int __cdecl _iswspace(unsigned int);
struct Cursor {
    unsigned short* current;
    unsigned short* next;
    unsigned short* end;
    unsigned int ch;
    bool entities;
    void FUN_009866A0();
};
struct Buffer {
    int unk0;
    Cursor cursor;
    unsigned short* data;
    unsigned int capacity;
    unsigned int length;
    void Append(const void*, unsigned int);
    void FUN_00985840(unsigned int);
    void FUN_00987570(unsigned short**, int*);
};
// Reads a token, expanding entities into the buffer when needed.
// FUNCTION: 0x00987570
void Buffer::FUN_00987570(unsigned short** out, int* lengthOut) {
    Cursor* cur = &cursor;
    *out = cur->current;
    *lengthOut = 0;
    bool expanded = false;
    while (cur->current < cur->end) {
        unsigned int c = cursor.ch;
        if (c == '=' || c == '>' || c == '<' || c == '/' || _iswspace(c)) break;
        if (cur->entities && *cur->current == '&') {
            if (!expanded) {
                length = 0;
                Append(*out, *lengthOut);
                expanded = true;
            }
            FUN_00985840(cursor.ch);
        } else if (expanded) {
            Append(*(unsigned short* volatile*)&cur->current, cur->next - cur->current);
        } else {
            *lengthOut += cur->next - cur->current;
        }
        cur->current = cur->next;
        if (cur->entities && *cur->current == '&') {
            cur->FUN_009866A0();
        } else if (cur->current < cur->end) {
            cur->ch = *cur->current;
            cur->next = cur->current + 1;
        }
    }
    if (expanded) {
        *out = data;
        *lengthOut = length;
    }
}



