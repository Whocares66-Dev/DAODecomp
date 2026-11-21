#pragma once
namespace std {
template <class T> struct vector {
    int unk0, unk4, unk8, unkC;
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}
class IExternalDeviceCaps {
public:
    virtual ~IExternalDeviceCaps() = 0;
    virtual int vf04() = 0;
    virtual void* vf08() = 0;
    virtual void* vf0C() = 0;
};
namespace Graphics {
class ExternalDeviceCaps : public IExternalDeviceCaps {
public:
    virtual ~ExternalDeviceCaps() {}
    virtual int vf04() { return unk24; }
    virtual void* vf08() { return &multisampleTypes; }
    virtual void* vf0C() { return &displayModes; }
    ExternalDeviceCaps();
    std::vector<unsigned int> multisampleTypes;
    std::vector<void*> displayModes;
    int unk24;
};
}
