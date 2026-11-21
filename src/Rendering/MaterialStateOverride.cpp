#include "../../include/Graphics/MaterialStateOverride.h"

// From src/Rendering/0x004F25B0_Graphics_MaterialStateOverride_IsIdle.cpp
// FUNCTION: 0x004F25B0
unsigned char Graphics::MaterialStateOverride::IsIdle()
{
    return mode == 6;
}

// From src/Rendering/0x004F3200_Graphics_MaterialStateOverride_End.cpp
// FUNCTION: 0x004F3200
void Graphics::MaterialStateOverride::End()
{
    mode = 6;
    dirty = 0;
    if (opacityValue == 0) {
        static std::wstring s_opacityMultiplierName(L"mml_fOpacityMultiplier");
        opacityValue = instance->GetFloatParameter(&s_opacityMultiplierName);
    }
    if (opacityValue != 0) {
        *opacityValue = 1.0f;
    }
}

// From src/Rendering/0x004F32A0_Graphics_MaterialStateOverride_ApplyToPass.cpp
// FUNCTION: 0x004F32A0
void Graphics::MaterialStateOverride::ApplyToPass(PassEntry* entry)
{
    unsigned count = states.size();
    DeviceStatePair* p = states.data();
    for (unsigned i = 0; i < count; ++i) {
        DeviceStatePair* d = entry->state.GetDword_0x0()->FindDeviceState(p[i].first);
        if (d) {
            d->second = p[i].second;
        } else {
            entry->state.GetDword_0x0()->AddDeviceStatePair(&p[i]);
        }
    }
}

// From src/Rendering/0x004F3790_Graphics_MaterialStateOverride_MaterialStateOverride.cpp
// FUNCTION: 0x004F3790
Graphics::MaterialStateOverride::~MaterialStateOverride()
{
    passBindings.Clear();
}

// From src/Rendering/0x004F4380_Graphics_MaterialStateOverride_AddState.cpp
// FUNCTION: 0x004F4380
void Graphics::MaterialStateOverride::AddState(int state, int value)
{
    std::pair<int,int> p;
    p.first = state;
    p.second = value;
    ((Core::Core*)&states)->push_back(p);
    builtForTechnique = 0;
}

// From src/Rendering/0x004F43C0_Graphics_MaterialStateOverride_SetOpacity.cpp
// FUNCTION: 0x004F43C0
void Graphics::MaterialStateOverride::SetOpacity(float opacity)
{
    if (opacityValue == 0) {
        static std::wstring s_opacityMultiplierName(L"mml_fOpacityMultiplier");
        opacityValue = instance->GetFloatParameter(&s_opacityMultiplierName);
        if (opacityValue == 0) {
            instance->SetFloatParameter(&s_opacityMultiplierName, &opacity, false);
            opacityValue = instance->GetFloatParameter(&s_opacityMultiplierName);
            return;
        }
    }
    *opacityValue = opacity;
}

// From src/Rendering/0x004F44A0_Graphics_MaterialStateOverride_ClearStates.cpp
// FUNCTION: 0x004F44A0
void Graphics::MaterialStateOverride::ClearStates()
{
    ((Core::Core*)&states)->VectorClear<std::pair<int,int> >(0);
    builtForTechnique = 0;
}

// From src/Rendering/0x004F44C0_Graphics_MaterialStateOverride_Reset.cpp
// FUNCTION: 0x004F44C0
void Graphics::MaterialStateOverride::Reset(int m)
{
    ClearStates();
    mode = m;
    dirty = 0;
}

// From src/Rendering/0x004F4D20_Graphics_MaterialStateOverride_MaterialStateOverride.cpp
// FUNCTION: 0x004F4D20
Graphics::MaterialStateOverride::MaterialStateOverride()
    : mode(6), states(0), builtForTechnique(0), instance(0), dirty(0), pad1(0), passBindings(0)
{
    opacityValue = 0;
}

// From src/Rendering/0x004F53F0_Graphics_MaterialStateOverride_Rebuild.cpp
// FUNCTION: 0x004F53F0
void Graphics::MaterialStateOverride::Rebuild()
{
    if (instance && StatesSize()) {
        MaterialSemantic* sem = (MaterialSemantic*)((SmartData::Attribute*)instance)->Get();
        builtForTechnique = sem;
        if (sem) {
            MaterialTechnique* tech = sem->GetTechnique();
            std::vector<MaterialPass*>* list = tech->GetPasses();
            unsigned int count;
            if (list->first == 0) {
                count = 0;
            } else {
                count = ((int)list->last - (int)list->first) >> 2;
            }
            MaterialPass** pv = list->begin();
            if (count > 1) {
                count = 1;
            }
            MaterialPassStateArray* pb = &passBindings;
            ((const MaterialPassStateArray*)pb)->Clear();
            pb->Resize(count);
            {
                for (unsigned int i = 0; i < count; i = i + 1) {
                    PassEntry* e = (i >= pb->count) ? &s_defaultEntry : &pb->data[i];
                    e->pass = pv[i];
                    StateBlockRef* r = pv[i]->GetStateBlockRef();
                    if (r->count != 0) {
                        PassEntry* e2 = (i >= pb->count) ? &s_defaultEntry : &pb->data[i];
                        r->GetDword_0x0()->Clone(&e2->state);
                        PassEntry* e3 = (i >= pb->count) ? &s_defaultEntry : &pb->data[i];
                        ApplyToPass(e3);
                    }
                }
            }
        }
    }
}

// From src/Rendering/0x004F5720_Graphics_MaterialStateOverride_Apply.cpp
// FUNCTION: 0x004F5720
void Graphics::MaterialStateOverride::Apply()
{
    if (instance != 0 && dirty != 0) {
        if (builtForTechnique != ((SmartData::Attribute*)instance)->Get()) {
            Rebuild();
            if (builtForTechnique == 0) {
                return;
            }
        }
        unsigned n = passBindings.count;
        void* base = passBindings.GetDword_0x0();
        if (n > 0) {
            unsigned* p = (unsigned*)base;
            do {
                ((MaterialPass*)*p)->SetStateOverride(p + 1);
                p = p + 3;
                n = n - 1;
            } while (n != 0);
        }
        pad1 = 1;
    }
}


