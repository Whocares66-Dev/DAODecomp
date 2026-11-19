namespace std {
template <class T>
struct vector {
    int unk0, unk4, unk8, unkC;
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace Graphics {

class IExternalDeviceCaps {
public:
    virtual ~IExternalDeviceCaps() {}
};

class ExternalDeviceCaps : public IExternalDeviceCaps {
public:
    ExternalDeviceCaps();
    virtual ~ExternalDeviceCaps() {}
    std::vector<unsigned int> multisampleTypes;
    std::vector<void*> displayModes;
};

// FUNCTION: 0x00867830
ExternalDeviceCaps::ExternalDeviceCaps()
    : multisampleTypes(0), displayModes(0) {
}

}
