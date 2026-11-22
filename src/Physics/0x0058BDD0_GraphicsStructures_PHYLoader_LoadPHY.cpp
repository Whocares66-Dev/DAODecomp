// best attempt, score 4 (0 = match), GPT-6.1 Sol (Codex): NAME: 0x0058BB90 ReadPHYRoot cannot be right because the call passes PHYLoader this in ECX and a StructReader pointer on the stack (ret 4); the truthful declaration is GraphicsStructures::PHYLoader::ReadPHYRoot. All 299 bytes now match, score 4 is solely this name reference. Solved prior six-byte scheduling mismatch by using a typed SynchSafePointer inline copy constructor forwarding to SynchSafePointer<void> copy constructor; this emits the ESP temporary store before mov ecx,esp. Checks 1 and 3 score 10, check 2 compile error, checks 4-8 score 4 with zero bytes different. Stopping under AGENTS.md explicit zero-byte NAME rule; no fake class or free-function name used.
// Load a GFF4 physics image after selecting the output builder.
// Typed SynchSafePointer copy forwards to the void specialization; this also
// reproduces the ordering of the outgoing argument temporary stores.

namespace Multithreading {
template<class T> class SynchSafePointer;
template<> class SynchSafePointer<void> {
public:
    SynchSafePointer(const SynchSafePointer& p);
    int unk0;
    unsigned char weak;
};
template<class T> class SynchSafePointer : public SynchSafePointer<void> {
public:
    __forceinline SynchSafePointer(const SynchSafePointer& p) : SynchSafePointer<void>(p) {}
};
}

namespace Gff4 {
class StructReader {
public:
    int unk0;
    unsigned char weak;
    int unk8;
    int unkC;
};
class ImageView {
public:
    void* GetRootStructReader(void* out);
    int* unk0;
    unsigned unk4;
    __forceinline bool IsGff() {
        return unk0 != 0 && unk4 > 0x1c && unk0[0] == 0x20464647 && unk0[1] == 0x302e3456;
    }
};
}

namespace GraphicsStructures {
class PHYLoaderPart {
public:
    virtual ~PHYLoaderPart();
};

class PHYToBlueprintBuilder : public PHYLoaderPart {
public:
    PHYToBlueprintBuilder();
    void SetBlueprint(Multithreading::SynchSafePointer<int> bp);
private:
    char pad[0x30 - 4];
};

class PHYToXMLBuilder : public PHYLoaderPart {
public:
    PHYToXMLBuilder();
private:
    char pad[0x3c - 4];
};

class PHYLoader {
public:
    bool LoadPHY(void* data, unsigned size, int type);
private:
    bool ReadPHYRoot(Gff4::StructReader* reader);
    PHYLoaderPart* part;
    Multithreading::SynchSafePointer<int> sync;
};
}

// FUNCTION: 0x0058BDD0
bool GraphicsStructures::PHYLoader::LoadPHY(void* data, unsigned size, int type)
{
    if (part) {
        delete part;
    }
    if (type == 1) {
        PHYToBlueprintBuilder* p = new PHYToBlueprintBuilder();
        p->SetBlueprint(sync);
        part = p;
    } else if (type == 0) {
        part = new PHYToXMLBuilder();
    }
    Gff4::ImageView view;
    view.unk0 = (int*)data;
    view.unk4 = size;
    if (!view.IsGff()) {
        return false;
    }
    Gff4::StructReader reader;
    view.GetRootStructReader(&reader);
    return ReadPHYRoot(&reader);
}
