#pragma once
namespace GFxResourceKey {
class KeyInterface {
public:
    virtual ~KeyInterface();
    virtual void vf04() = 0;
    virtual void vf08() = 0;
    virtual int vf0C(int) = 0;
    virtual unsigned int vfunction5(unsigned char* p) = 0;
    virtual bool vfunction6(int param1, int* param2) = 0;
    virtual int vf18(int);
};
}
class GFxMovieDefImplKeyInterface : public GFxResourceKey::KeyInterface {
public:
    virtual ~GFxMovieDefImplKeyInterface();
    virtual void vf04();
    virtual void vf08();
    virtual int vf0C(int);
    virtual unsigned int vfunction5(unsigned char* p);
    virtual bool vfunction6(int param1, int* param2);
    char FUN_00917E00(int b);
};
