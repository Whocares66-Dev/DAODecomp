namespace ECMemory {
void operator_delete(void* p) throw();
}

namespace std {
struct string {
    int alloc;
    union {
        void* ptr;
        char buf0;
    };
    int pad[3];
    unsigned int size;
    unsigned int res;
    ~string() {
        if (res >= 0x10) {
            ECMemory::operator_delete(ptr);
        }
        res = 0xf;
        size = 0;
        buf0 = 0;
    }
};
}

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};

class MaterialArtParameter : public IMemoryFootprint {
public:
    int pad4[4];
    virtual void GetType() = 0;
};

class MaterialArtTexture : public MaterialArtParameter {
public:
    std::string name;
    virtual ~MaterialArtTexture();
    virtual void GetMemoryFootprint(int* a, int* b);
    virtual void GetType();
};
}

// FUNCTION: 0x0050F350
Graphics::MaterialArtTexture::~MaterialArtTexture()
{
}
