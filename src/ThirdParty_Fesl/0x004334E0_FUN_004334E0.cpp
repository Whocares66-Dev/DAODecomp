#include <string.h>
struct FeslData
{
    int text[16];
    int unk40, unk44;
    char unk48;
    void FUN_00431710(int, int);
};
struct FeslSink
{
    virtual void unk0();
    virtual void Send(int, void *);
};
struct FeslObject
{
    int unk0;
    FeslSink *sink;
    int unk8, unkC, unk10, unk14;
};
struct Packet
{
    int type, subtype;
    FeslData data;
    int padding[16];
};
// Sends a type 6 packet containing a copy of the supplied data when inactive.
// FUNCTION: 0x004334E0
void __fastcall FUN_004334E0(FeslObject *self, void *, FeslData *input)
{
    if (!self->unk14)
    {
        Packet p;
        p.type = 6;
        p.subtype = 1;
        p.data.unk40 = 0;
        p.data.unk44 = 0;
        p.data.unk48 = 0;
        *(char *)p.data.text = 0;
        if (!input)
            *(char *)p.data.text = 0;
        else
            strncpy((char *)p.data.text, (const char *)input->text, 64);
        p.data.unk48 = input->unk48;
        p.data.FUN_00431710(input->unk40, input->unk44);
        self->sink->Send(12, &p);
        p.data.FUN_00431710(0, 0);
    }
}
