#pragma once

class GRefCountBaseImpl {
public:
    virtual ~GRefCountBaseImpl();
};

template<class T> class GRefCountBase : public GRefCountBaseImpl {};

class GJPEGSystem : public GRefCountBase<GJPEGSystem> {
public:
    virtual ~GJPEGSystem();
    virtual void unk1() = 0;
    virtual void unk2() = 0;
    virtual void unk3() = 0;
    virtual void unk4() = 0;
    virtual void unk5() = 0;
};
