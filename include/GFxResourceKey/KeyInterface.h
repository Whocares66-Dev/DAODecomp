#pragma once

class GFxResourceKey {
public:
    class KeyInterface {
    public:
        virtual ~KeyInterface() {}
        virtual void AddRef(void*) = 0;
        virtual void Release(void*) = 0;
        virtual int vfunction4(int) = 0;
        virtual unsigned vfunction5(void*) = 0;
        virtual unsigned char vfunction6(void*, int*) = 0;
        virtual int vf18(int);
        KeyInterface* vfunction1(unsigned char flags);
        static void GFxResourceKey_KeyInterface_dtor_at_c1b7b0();
    };

    KeyInterface* iface;
    void* handle;
};
