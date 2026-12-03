#include "Graphics/MaterialState.h"
#include "Graphics/MaterialStateOverride.h"
#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/MaterialSemantic.h"
#include "Graphics/MaterialTechnique.h"

// From src/Rendering/0x004F25B0_Graphics_MaterialStateOverride_IsIdle.cpp

// From src/Rendering/0x004F3200_Graphics_MaterialStateOverride_End.cpp
// FUNCTION: 0x004F3200
void Graphics::MaterialStateOverride::End()
{
    mode = 6;
    dirty = 0;
    if (opacityValue == 0)
    {
        static ECBase::ECString s_opacityMultiplierName(L"mml_fOpacityMultiplier");
        opacityValue = instance->GetFloatParameter(&s_opacityMultiplierName);
    }
    if (opacityValue != 0)
    {
        *opacityValue = 1.0f;
    }
}

// From src/Rendering/0x004F32A0_Graphics_MaterialStateOverride_ApplyToPass.cpp
// FUNCTION: 0x004F32A0
void Graphics::MaterialStateOverride::ApplyToPass(MaterialPassStateArray::PassBinding *entry)
{
    unsigned count = states.size();
    DeviceStatePair *p = states.Begin();
    for (unsigned i = 0; i < count; ++i)
    {
        DeviceStatePair *d = ((MaterialState *)entry->states.GetDword_0x0())->FindDeviceState(p[i].first);
        if (d)
        {
            d->second = p[i].second;
        }
        else
        {
            ((MaterialState *)entry->states.GetDword_0x0())->AddDeviceStatePair(&p[i]);
        }
    }
}

// From
// src/Rendering/0x004F3790_Graphics_MaterialStateOverride_MaterialStateOverride.cpp
// FUNCTION: 0x004F3790
Graphics::MaterialStateOverride::~MaterialStateOverride()
{
}

// From src/Rendering/0x004F4380_Graphics_MaterialStateOverride_AddState.cpp
// FUNCTION: 0x004F4380
void Graphics::MaterialStateOverride::AddState(int state, int value)
{
    DeviceStatePair p;
    p.first = state;
    p.second = value;
    states.push_back(p);
    builtForTechnique = 0;
}

// From src/Rendering/0x004F43C0_Graphics_MaterialStateOverride_SetOpacity.cpp
// FUNCTION: 0x004F43C0
void Graphics::MaterialStateOverride::SetOpacity(float opacity)
{
    if (opacityValue == 0)
    {
        static ECBase::ECString s_opacityMultiplierName(L"mml_fOpacityMultiplier");
        opacityValue = instance->GetFloatParameter(&s_opacityMultiplierName);
        if (opacityValue == 0)
        {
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
    states.Clear(false);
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

// From
// src/Rendering/0x004F4D20_Graphics_MaterialStateOverride_MaterialStateOverride.cpp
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
    if (instance && StatesSize())
    {
        MaterialSemantic *sem = instance->GetSemantic();
        builtForTechnique = sem;
        if (sem)
        {
            MaterialTechnique *tech = (MaterialTechnique *)sem->GetTechnique();
            std::vector<MaterialPass *> *list = tech->GetPasses();
            unsigned int count = list->size();
            typedef MaterialPass **(std::vector<MaterialPass *>::*FirstFn)();
            MaterialPass **pv =
                (list->*reinterpret_cast<FirstFn>(
                            static_cast<std::vector<MaterialPass *>::iterator (std::vector<MaterialPass *>::*)()>(
                                &std::vector<MaterialPass *>::begin)))();
            if (count > 1)
            {
                count = 1;
            }
            MaterialPassStateArray *pb = &passBindings;
            ((const MaterialPassStateArray *)pb)->Clear();
            pb->Resize(count);
            {
                for (unsigned int i = 0; i < count; i = i + 1)
                {
                    MaterialPassStateArray::PassBinding *e = (i >= pb->count) ? &s_defaultEntry : &pb->data[i];
                    e->pass = (int)pv[i];
                    ResourceHandle *r = pv[i]->GetStateBlockRef();
                    if ((int)r->target != 0)
                    {
                        MaterialPassStateArray::PassBinding *e2 = (i >= pb->count) ? &s_defaultEntry : &pb->data[i];
                        ((MaterialState *)r->GetDword_0x0())->Clone(&e2->states);
                        MaterialPassStateArray::PassBinding *e3 = (i >= pb->count) ? &s_defaultEntry : &pb->data[i];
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
    if (instance != 0 && dirty != 0)
    {
        if (builtForTechnique != instance->GetSemantic())
        {
            Rebuild();
            if (builtForTechnique == 0)
            {
                return;
            }
        }
        unsigned n = passBindings.count;
        void *base = passBindings.GetDword_0x0();
        if (n > 0)
        {
            unsigned *p = (unsigned *)base;
            do
            {
                ((MaterialPass *)*p)->SetStateOverride(p + 1);
                p = p + 3;
                n = n - 1;
            } while (n != 0);
        }
        pad1 = 1;
    }
}

// From src/Rendering/0x004F4900_Graphics_SetMaterialOpacity.cpp
// FUNCTION: 0x004F4900
bool Graphics::MaterialStateOverride::SetMaterialOpacity(int id, float opacity)
{
    if (id == mode)
    {
        if (opacity >= 0.0f)
            SetOpacity(opacity);
        dirty = true;
        return true;
    }
    return false;
}

void Graphics::MaterialStateOverride::SetInstance(MaterialObjectInstance *owner)
{
    instance = owner;
}
// FUNCTION: 0x004F3540 std::vector<Graphics::DeviceStatePair>::operator=

Graphics::MaterialPassStateArray::PassBinding Graphics::MaterialStateOverride::s_defaultEntry;
