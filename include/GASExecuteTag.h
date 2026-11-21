#pragma once

class GASExecuteTag {
public:
    virtual ~GASExecuteTag() {}
    virtual void NoOp_4(void* p);
    virtual void FUN_009100C0(void* p, int unused);
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();

    virtual void vfunction9(unsigned* output);
    GASExecuteTag* DeletingDestructor(unsigned char flags);
};
