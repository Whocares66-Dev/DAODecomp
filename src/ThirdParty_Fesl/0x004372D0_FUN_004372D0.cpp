#include <string.h>
struct FeslValue
{
    bool FUN_0041DC70(const FeslValue &) const;
};
struct Packet
{
    unsigned char Equals(const Packet &) const;
};
typedef struct
{
    void *slots[1];
    const char *(__thiscall *text)(void *);
    void *slots2[5];
    bool(__thiscall *isValue)(void *);
    FeslValue *(__thiscall *value)(void *);
} VTable;
typedef struct
{
    VTable *vt;
} Object;
// Compares value fields when available, otherwise compares text
// case-insensitively.
// FUNCTION: 0x004372D0
int FUN_004372D0(Object *a, Object *b)
{
    if (a->vt->isValue(a) && !b->vt->isValue(b))
        return -1;
    if (!a->vt->isValue(a) && b->vt->isValue(b))
        return 1;
    if (a->vt->isValue(a) && b->vt->isValue(b))
    {
        if (a->vt->value(a)->FUN_0041DC70(*b->vt->value(b)))
            return -1;
        return !((Packet *)a->vt->value(a))->Equals(*(Packet *)b->vt->value(b));
    }
    return _stricmp(a->vt->text(a), b->vt->text(b));
}
