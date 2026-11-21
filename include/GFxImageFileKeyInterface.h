#pragma once
namespace GFxResourceKey {
class KeyInterface {
public:
    virtual ~KeyInterface() {}
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual int vfunction5(int);
    virtual unsigned char vfunction6(int, int*);
    virtual void vf18();
};
}
class GFxImageFileKeyInterface : public GFxResourceKey::KeyInterface {
public:
    virtual ~GFxImageFileKeyInterface() {}
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual int vfunction5(int param_1);
    virtual unsigned char vfunction6(int param_1, int* param_2);
    static int __stdcall vfunction7(void* p);
};
