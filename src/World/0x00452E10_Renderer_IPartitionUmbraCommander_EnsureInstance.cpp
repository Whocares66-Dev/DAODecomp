void* operator_new(unsigned int size);

namespace Stub {
struct Stub0 {
    void* ClearDword_0x0() throw();
};
}

namespace Umbra {
class Commander {
public:
    Commander();
    virtual ~Commander() {}
    virtual void command(unsigned int command);
    int unk4;
};
}

namespace Renderer {
class IPartitionUmbraCommander : public Umbra::Commander {
public:
    __forceinline IPartitionUmbraCommander() : Umbra::Commander() {
        unk8 = 0;
        ((Stub::Stub0*)&unkC)->ClearDword_0x0();
    }
    virtual ~IPartitionUmbraCommander();
    virtual void command(unsigned int command);
    static void EnsureInstance();
    int unk8;
    int unkC;
    int unk10;
};
}

extern Renderer::IPartitionUmbraCommander* g_pIPartitionUmbraCommander;

// FUNCTION: 0x00452E10
void Renderer::IPartitionUmbraCommander::EnsureInstance()
{
    if (g_pIPartitionUmbraCommander == 0) {
        g_pIPartitionUmbraCommander = new IPartitionUmbraCommander();
    }
}




