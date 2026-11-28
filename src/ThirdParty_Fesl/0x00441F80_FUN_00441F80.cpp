#include <string.h>
struct FeslObject
{
    virtual void vf00();
    virtual int vf04();
    virtual int vf08();
};
struct FeslManager
{
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual FeslObject *vf1C();
};
extern FeslManager *DAT_00C1DA08;
extern const char *DAT_00BF1088;
struct FeslContext
{
    int FUN_004419B0(int, int);
};
struct FeslState
{
    int unk0[2];
    char unk8[56];
    int unk40;
    void FUN_00441F80();
};
// Copies the client name and initializes the enclosing object using manager
// values.
// FUNCTION: 0x00441F80
void FeslState::FUN_00441F80()
{
    FeslObject *p = DAT_00C1DA08->vf1C();
    int a = p->vf04();
    int b = p->vf08();
    strcpy(unk8, DAT_00BF1088);
    if (!((FeslContext *)((char *)this - 8))->FUN_004419B0(a, b))
        unk40 = 2;
}
