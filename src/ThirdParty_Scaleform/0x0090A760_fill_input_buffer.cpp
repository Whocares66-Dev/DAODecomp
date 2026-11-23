struct FileVTable { void* unk[10]; unsigned (__thiscall *read)(void*, unsigned char*, unsigned); };
struct File { FileVTable* vtable; };
struct Source { unsigned char* next; unsigned count; char pad[20]; File* file; unsigned char start; unsigned char buffer[4096]; };
struct Decompress { char pad[24]; Source* source; };
// FUNCTION: 0x0090A760
bool fill_input_buffer(Decompress* c) {
    Source* s = c->source;
    unsigned char* buffer = s->buffer;
    unsigned n = s->file->vtable->read(s->file, buffer, 4096);
    if (n <= 0) {
        if (s->start) return false;
        buffer[0] = 0xff;
        s->buffer[1] = 0xd9;
        n = 2;
    }
    if (s->start && n >= 4 && buffer[0] == 0xff && s->buffer[1] == 0xd9 && s->buffer[2] == 0xff && s->buffer[3] == 0xd8) {
        s->buffer[1] = 0xd8;
        s->buffer[3] = 0xd9;
    }
    s->next = buffer;
    s->count = n;
    s->start = 0;
    return true;
}

