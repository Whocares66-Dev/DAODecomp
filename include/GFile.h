#pragma once
class GRefCountBaseImpl {
public:
    GRefCountBaseImpl() throw();
    virtual ~GRefCountBaseImpl() throw();
    bool SetRefCountMode(unsigned int) throw();
    int unk4, unk8, unkC;
};
template<class T> class GRefCountBase : public GRefCountBaseImpl {};
class GFileConstants {};
class GFile : public GRefCountBase<GFile>, public GFileConstants {
public:
    GFile();
    virtual ~GFile() throw();
    virtual void v1() = 0; virtual void v2() = 0; virtual void v3() = 0;
    virtual void v4() = 0; virtual void v5() = 0; virtual void v6() = 0;
    virtual void v7() = 0; virtual void v8() = 0; virtual void v9() = 0;
    virtual void v10() = 0; virtual void v11() = 0; virtual void v12() = 0;
    virtual void v13() = 0; virtual void v14() = 0; virtual void v15() = 0;
    virtual void v16() = 0; virtual void v17() = 0; virtual void v18() = 0;
};

