#pragma once

class GASExecuteTag
{
  public:
    virtual ~GASExecuteTag() throw()
    {
    }
    virtual void NoOp_4(void *p);
    virtual void vf08(void *p, int unused);
    virtual void vf0C(void *p);
    virtual void vf10(void *p, int unused);
    virtual bool vf14();
    virtual bool vf18();
    virtual bool vf1C();
    virtual void vfunction9(unsigned *output);

    GASExecuteTag *DeletingDestructor(unsigned char flags);
};
