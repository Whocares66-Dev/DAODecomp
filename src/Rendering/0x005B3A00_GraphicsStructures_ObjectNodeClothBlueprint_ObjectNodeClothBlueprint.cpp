// Candidate for 0x005B3A00 GraphicsStructures::ObjectNodeClothBlueprint::~ObjectNodeClothBlueprint.

namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    int stand_in[7];
};
}

void operator delete(void* p);

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};
}

namespace GraphicsStructures {
class ObjectNodeBlueprint : public Graphics::IMemoryFootprint {
public:
    ObjectNodeBlueprint();
    virtual ~ObjectNodeBlueprint();
    virtual void GetMemoryFootprint(int* a, int* b);
    int pad[(0x130 - 4) / 4];
};

class ClothDescription {
public:
    ~ClothDescription();
};

class ClothSimObject {
public:
    virtual ~ClothSimObject();
};

class ObjectNodeClothBlueprint : public GraphicsStructures::ObjectNodeBlueprint {
public:
    ObjectNodeClothBlueprint();
    virtual ~ObjectNodeClothBlueprint();
    virtual void* Instantiate(void** cursor, void* a2, void* owner, void* a4, void* a5, void* a6);
    virtual unsigned int GetNodeSize();
    std::wstring w130;
    std::wstring w14C;
    std::wstring w168;
    char b184;
    char pad185[3];
    ClothDescription* clothDesc;
    ClothSimObject* sim;
    int i190;
};
}

// FUNCTION: 0x005B3A00
GraphicsStructures::ObjectNodeClothBlueprint::~ObjectNodeClothBlueprint()
{
    if (this->clothDesc) {
        delete this->clothDesc;
        this->clothDesc = 0;
    }
    if (this->sim) {
        delete this->sim;
        this->sim = 0;
    }
}
