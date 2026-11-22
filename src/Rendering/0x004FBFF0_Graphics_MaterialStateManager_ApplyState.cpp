// best attempt, score 13 (0 = match), sol, from a run that did not finish (error: The last 13 differences remain after the declaration and pointer variants. I have six checks left and am using them on t)
#include "Graphics/IMemoryFootprint.h"
#include "ResourceHandle.h"
// Candidate for 0x004FBFF0 Graphics::MaterialStateManager::ApplyState. Check: python tools/daocheck.py <this file>

namespace Graphics {
    struct MaterialState;

    class GraphicsDriver {
    public:
        virtual void vf00();
        virtual void vf04();
        virtual void vf08();
        virtual void vf0C();
        virtual void vf10();
        virtual void vf14();
        virtual void vf18();
        virtual void vf1C();
        virtual void vf20();
        virtual void vf24();
        virtual void vf28();
        virtual void vf2C();
        virtual void vf30();
        virtual void vf34();
        virtual void vf38();
        virtual void vf3C();
        virtual void vf40();
        virtual void vf44();
        virtual void vf48();
        virtual void vf4C();
        virtual void vf50();
        virtual void vf54();
        virtual void vf58();
        virtual void vf5C();
        virtual void vf60();
        virtual void vf64();
        virtual void vf68();
        virtual void vf6C();
        virtual void vf70();
        virtual void vf74();
        virtual void vf78();
        virtual void vf7C();
        virtual void vf80();
        virtual void vf84();
        virtual void vf88();
        virtual void vf8C();
        virtual void vf90();
        virtual void vf94();
        virtual void vf98();
        virtual void SetRenderState(int state, int value);
        virtual void vfA0();
        virtual void SetSamplerState(int stage, int type, int value);
    };

    GraphicsDriver* __cdecl GetCurrentDriver();

    struct MaterialSamplerState {
        int stage;
        int state;
        int value;
        unsigned char useIndex;
        unsigned char pad0D[3];
        unsigned short index;
        unsigned char pad12[0x32];
    };
}

struct EightByteElement {
    int state;
    int value;
};

namespace std {
    template <class T>
    struct vector {
        void _Tidy();
        ~vector() { _Tidy(); }
        __declspec(noalias) void GetRange(void** begin, void** end);
        int pad[4];
    };
}

struct Core {
    template<class T> void GetVectorRange(T** begin, T** end);
};

namespace Console {
    class ConsoleString {
    public:
        int* GetColor();
    };
}

namespace General {
    struct SafePointer {
        int raw;
        SafePointer& Assign(void* target);
        void* GetDword_0x0();
    };
}

namespace Multithreading {
    template <class T>
    struct SynchSafePointer {
        T* raw;
        bool weak;
        T* GetDword_0x0();
        void MakeWeak();
    };
}

namespace Graphics {
    struct MaterialState {
        int pad0[0x13];
        int unk4C;
        unsigned short unk50;
        std::vector<MaterialSamplerState>* FUN_00423DF0();
        int GetDword_0x4C();
    };

    class MaterialStateManager : public IMemoryFootprint {
    public:
        virtual void PurgeExpired();
        virtual ~MaterialStateManager();
        virtual void GetMemoryFootprint(int* a, int* b);
        void ApplyState(void* state);

        std::vector<Multithreading::SynchSafePointer<MaterialState>> IMemoryFootprint_data;
        Multithreading::SynchSafePointer<MaterialState> sp14;
        Multithreading::SynchSafePointer<MaterialState> sp1c;
        unsigned int unk24;
        GraphicsDriver* unk28;
        int pad2C[0x1A];
        unsigned char* unk94;
        unsigned char* unk98;
        int unk9C[0x33];
        int unk168[16][12];
        int pad468[0x60];
        unsigned char* unk5E8;
        unsigned char* unk5EC;
        unsigned char unk5F0;
    };
}

// FUNCTION: 0x004FBFF0
void Graphics::MaterialStateManager::ApplyState(void* state)
{
    Multithreading::SynchSafePointer<MaterialState>* statePtr = (Multithreading::SynchSafePointer<MaterialState>*)state;
    MaterialSamplerState* samplerBegin;
    MaterialSamplerState* samplerEnd;
    statePtr->GetDword_0x0()->FUN_00423DF0()->GetRange((void**)&samplerBegin, (void**)&samplerEnd);

    EightByteElement* renderBegin;
    EightByteElement* renderEnd;
    ((Core*)((Console::ConsoleString*)statePtr->GetDword_0x0())->GetColor())->GetVectorRange(&renderBegin, &renderEnd);

    GraphicsDriver* driver = GetCurrentDriver();
    unk28 = driver;

    if (unk5F0 != 0) {
        ((General::SafePointer*)&sp1c)->Assign(0);
        unk24 = -1;
    }

    unsigned int id = *(unsigned short*)((char*)statePtr->GetDword_0x0() + 0x50);
    if (sp1c.raw != 0) {
        if (statePtr->GetDword_0x0()->GetDword_0x4C() == sp1c.GetDword_0x0()->GetDword_0x4C() && unk24 == id) {
            return;
        }
    }

    unk24 = id;
    *(ResourceHandle*)&sp1c = *(const ResourceHandle*)state;
    sp1c.MakeWeak();

    EightByteElement* it = renderBegin;
    EightByteElement* renderEndCopy = renderEnd;
    for (; it != renderEndCopy; ++it) {
        unk94[it->state] = (unk9C[it->state] != it->value);
        driver->SetRenderState(it->state, it->value);
    }

    for (MaterialSamplerState* it = samplerBegin; it != samplerEnd; ++it) {
        if (it->useIndex == 0) {
            int& s = it->state;
            unk5E8[it->stage * 12 + s] = (unk168[it->stage][s] != it->value);
            driver->SetSamplerState(it->stage, s, it->value);
        } else {
            unsigned short index = it->index;
            if (index != 0xffff) {
                unk5E8[index * 12 + it->state] = (unk168[index][(volatile int&)it->state] != it->value);
                driver->SetSamplerState(index, it->state, it->value);
            }
        }
    }

    for (int i = 0; i < 0x33; ++i) {
        if (unk9C[i] != 0x7fffffff && unk98[i] != 0 && unk94[i] == 0) {
            driver->SetRenderState(i, unk9C[i]);
        }
    }

    for (int stage = 0; stage < 16; ++stage) {
        for (int type = 0; type < 12; ++type) {
            int idx = stage * 12 + type;
            if (unk168[stage][type] != 0x7fffffff && unk5EC[idx] != 0 && unk5E8[idx] == 0) {
                driver->SetSamplerState(stage, type, unk168[stage][type]);
            }
        }
    }

    if (unk5F0 != 0) {
        driver->SetRenderState(0x2f, 1);
        driver->SetRenderState(0x32, 0x32);
        driver->SetRenderState(0x30, 9);
        driver->SetRenderState(0x31, 9);
    }
}
