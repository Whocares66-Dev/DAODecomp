struct FeslStorage { char* begin; char* end; FeslStorage* FUN_0042A250(char*, char*); };
struct Input { int unk[16]; };
struct Owner { int unk[15]; int unk3C; Owner* FUN_0043C190(const Input*); };
struct Tail { int unk[4]; char unk10; Tail* FUN_0043FD80(const Tail*); };
struct Record { FeslStorage storage; int pad08[2]; Owner owner; Tail tail; Record* FUN_00440950(const Record*); };
// Assignment: copies storage, owner data, and trailing fields from another record.
// FUNCTION: 0x00440950
Record* Record::FUN_00440950(const Record* other) {
    if (other != this) storage.FUN_0042A250(other->storage.begin, other->storage.end);
    const Owner* s = &other->owner;
    Owner* d = &owner;
    d->FUN_0043C190((const Input*)s);
    d->unk3C = s->unk3C;
    const Tail* st = (const Tail*)(s + 1);
    Tail* dt = (Tail*)(d + 1);
    dt->FUN_0043FD80(st);
    dt->unk10 = st->unk10;
    return this;
}
