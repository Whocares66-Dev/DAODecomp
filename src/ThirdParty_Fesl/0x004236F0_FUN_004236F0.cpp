#include <string.h>
struct TagFieldOwner
{
    char pad[0x20];
    int unk20;
};
struct TelemApiRef;
struct TelemApi;
namespace DirtySDK
{
int TelemApiControl(TelemApi *, int, int, void *);
int TelemApiAuthorize(TelemApiRef *, char *);
int TelemApiStart(TelemApi *);
int TelemApiStatus(TelemApi *, int, void *, int);
} // namespace DirtySDK
struct Interface
{
    virtual void vf0();
    virtual void vf4(int, int, char *);
    char pad4[8];
    TelemApi *unkC;
    int unk10, unk14, unk18;
    void FUN_004236F0(TagFieldOwner *, int);
};
void __fastcall FUN_0041E6A0(Interface *);
struct OwnerArg
{
    TagFieldOwner *owner;
};
void *__fastcall FUN_00421D40(char *, OwnerArg);
struct Buffer256
{
    int v[64];
};
struct Buffer1024
{
    int v[256];
};
// Authorizes and starts telemetry, then selects the local control mode.
// FUNCTION: 0x004236F0
void Interface::FUN_004236F0(TagFieldOwner *owner, int unused)
{
    int local;

    struct
    {
        Buffer256 grant;
        Buffer1024 list1, list2;
    } lists;
    if (owner->unk20)
    {
        unk14 = owner->unk20;
        unk10 = 4;
        return;
    }
    OwnerArg arg = {owner};
    FUN_00421D40((char *)&lists.grant, arg);
    DirtySDK::TelemApiControl(unkC, 0x6364626c, 0, &lists.list2);
    if (DirtySDK::TelemApiAuthorize((TelemApiRef *)unkC, (char *)&lists.grant) == 0 &&
        DirtySDK::TelemApiStart(unkC) > 0)
    {
        unk10 = 3;
        DirtySDK::TelemApiStatus(unkC, 0x6c6f636c, &local, 4);
        if (strstr((char *)&lists.list2, (char *)&local))
        {
            unk18 = 0;
            DirtySDK::TelemApiControl(unkC, 0x68616c74, 1, 0);
        }
        else if (strstr((char *)&lists.list1, (char *)&local))
        {
            unk18 = 1;
            DirtySDK::TelemApiControl(unkC, 0x68616c74, 0, 0);
        }
        else
        {
            unk18 = 2;
            DirtySDK::TelemApiControl(unkC, 0x68616c74, 0, 0);
        }
        vf4(0x48445752, 0x434e5452, (char *)&local);
        FUN_0041E6A0(this);
        return;
    }
    unk14 = 99;
    unk10 = 4;
}
