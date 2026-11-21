#include "../../include/Graphics/MaterialPassTemp.h"
void* operator_new(unsigned int size);
int __cdecl _wcsicmp(const wchar_t*,const wchar_t*);
struct Stub { void NoOp_4(void*); };
void operator_delete(void*);
class Core { public: int unk0; void* begin; void* end; void* capacity; template<class T> __declspec(noinline) unsigned VectorIndexOf(const T& value) { T* last=(T*)end; if(last<(T*)begin) _invalid_parameter_noinfo(); T* first=(T*)begin; if((T*)end<first) _invalid_parameter_noinfo(); T* current=first; while(current!=last) { if(*current==value) break; ++current; } last=(T*)end; if(last<(T*)begin) _invalid_parameter_noinfo(); if(this==0) _invalid_parameter_noinfo(); if(current==last) return -1; first=(T*)begin; if((T*)end<first) _invalid_parameter_noinfo(); if(this==0) _invalid_parameter_noinfo(); return current-first; } };
#define pad0 ((int*)this + 1)
#define arrA (*(std::vector<Graphics::MaterialArtParameter*>*)((char*)this+0x94))
#define arrB (*(std::vector<Graphics::MaterialParam*>*)((char*)this+0xa4))
#define requiredStreams unkB4
#define effectStages unkC4
#define unk8C (*(int*)((char*)this+0x8c))
#define unkE8 (*(Graphics::MaterialEffectPass**)((char*)this+0xe8))
// From src/Rendering/0x00509090_Graphics_MaterialPassTemp_ReadAttributes.cpp
// FUNCTION: 0x00509090
void Graphics::MaterialPassTemp::ReadAttributes(const wchar_t** attributes)
{
    int i = 0;
    if (attributes[0] == 0)
        return;
    do {
        if (_wcsicmp(attributes[i], L"Name") == 0 || _wcsicmp(attributes[i], L"ID") == 0) {
            SetName(std::wstring(attributes[i + 1]));
        } else if (_wcsicmp(attributes[i], L"PixelShader") == 0) {
            SetPixelShader(std::wstring(attributes[i + 1]));
        } else if (_wcsicmp(attributes[i], L"VertexShader") == 0) {
            SetVertexShader(std::wstring(attributes[i + 1]));
        } else if (_wcsicmp(attributes[i], L"State") == 0) {
            SetEffectID(std::wstring(attributes[i + 1]));
        } else if (_wcsicmp(attributes[i], L"Effect") == 0) {
            std::wstring effect(attributes[i + 1]);
            unk78 = effect;
        }
        i += 2;
    } while (attributes[i] != 0);
}

// From src/Rendering/0x005093A0_Graphics_MaterialPassTemp_SetPixelShader.cpp
// FUNCTION: 0x005093A0
void Graphics::MaterialPassTemp::SetPixelShader(const std::wstring& value)
{
    unk40 = value;
}

// From src/Rendering/0x00509610_Graphics_MaterialPassTemp_SetVertexShader.cpp
// FUNCTION: 0x00509610
void Graphics::MaterialPassTemp::SetVertexShader(const std::wstring& value)
{
    vertexShader = value;
}

// From src/Rendering/0x0050AF10_Graphics_MaterialPassTemp_BuildPass.cpp
// FUNCTION: 0x0050AF10
void Graphics::MaterialPassTemp::BuildPass()
{
    this->pass = new MaterialPass();
    Stub* s = (Stub*)this->pass;
    s->NoOp_4(&pad0[1]);
    this->pass->SetVertexShaderName(this->vertexShader);
    this->pass->SetPixelShaderName(this->unk40);
    this->pass->LoadStateBlock(this->unk5C);
    this->pass->SetRequiredStreams(this->unkB4);

    unsigned count;
    if (arrA.first == 0)
        count = 0;
    else
        count = (unsigned)(arrA.last - arrA.first);
    for (unsigned i = 0; i < count; ++i) {
        this->pass->AddParameter(arrA[i]);
    }

    if (arrB.first == 0)
        count = 0;
    else
        count = (unsigned)(arrB.last - arrB.first);
    for (unsigned i = 0; i < count; ++i) {
        if (arrB[i]->unk20 != 0) this->pass->AddBinding(arrB[i]);
    }

    this->pass->vf10();
}

// From src/Rendering/0x0050B0C0_Graphics_MaterialPassTemp_BuildEffectPass.cpp
// FUNCTION: 0x0050B0C0
void Graphics::MaterialPassTemp::BuildEffectPass()
{
    MaterialEffectPass* pass = new MaterialEffectPass();
    pass->NoOp_4((ECBase::ECString&)unk8);
    pass->LoadFrameBufferEffect((ECBase::ECString&)unk78);
    unsigned n = ((ECBase::ECDynArray<ECBase::ECString>&)unkC4).size();
    if (n != 0) {
        for (unsigned i = 0; i < n; ++i)
            pass->AddStage(((ECBase::ECDynArray<ECBase::ECString>&)unkC4)[i]);
    } else {
        pass->AddAllStages();
    }
    pass->Load();
    unkE8 = pass;
}

// From src/Rendering/0x0050B2C0_Graphics_MaterialPassTemp_Build.cpp
// FUNCTION: 0x0050B2C0
void Graphics::MaterialPassTemp::Build()
{
    if (unk8C == 0) {
        BuildPass();
        return;
    }
    BuildEffectPass();
}

// From src/Rendering/0x0050BD10_Graphics_MaterialPassTemp_AddRequiredStream.cpp
// FUNCTION: 0x0050BD10
void Graphics::MaterialPassTemp::AddRequiredStream(const std::wstring& name)
{
    requiredStreams.push_back(name);
}

// From src/Rendering/0x0050BD20_Graphics_MaterialPassTemp_AddParam.cpp
// FUNCTION: 0x0050BD20
void Graphics::MaterialPassTemp::AddParam(Graphics::MaterialArtParameter* parameter, bool fromSet)
{
    if (parameter != 0) {
        if (fromSet) {
            TreeIter found;
            unkD4.Find(&found, parameter->nameId);
            Ins* ins = (Ins*)&found;
            ins->key = parameter->nameId;
            ins->value = parameter;
            TreeIter out;
            unkD4.insert(&out, ins);
        } else {
            TreeIter found;
            unkD4.Find(&found, parameter->nameId);
            if (found.valid) {
                Graphics::MaterialArtParameter* obj = *(Graphics::MaterialArtParameter**)unkD4.ValueOrDefault(found);
                unsigned index = ((Core*)&unk94)->VectorIndexOf((const unsigned&)obj);
                ((ECBase::ECDynArray<void*>*)&unk94)->RemoveAtSwap(index);
                unkD4.erase(&found, found.tree, found.node);
                if (obj != 0) {
                    delete obj;
                }
            }
        }
        ((std::vector<unsigned>&)unk94).push_back((const unsigned&)parameter);
    }
}

// From src/Rendering/0x0050BE00_Graphics_MaterialPassTemp_AddInternalParam.cpp
// FUNCTION: 0x0050BE00
void Graphics::MaterialPassTemp::AddInternalParam(Param* parameter, bool fromSet)
{
    struct { union { FindResult find; ParamPair entry; TreePosition erased; }; InsertResult inserted; } work;
    if (parameter != 0) {
        if (fromSet) {
            unkD4.TryFind(&work.find,parameter->GetID());
            work.entry.key = parameter->nameId;
            work.entry.value = parameter;
            unkD4.insert(&work.inserted,work.entry);
        } else {
            unkD4.TryFind(&work.find,parameter->GetID());
            if (work.find.found) {
                Param* value = *unkD4.ValueOrDefault(work.find);
                unsigned int idx = ((Core*)&unkA4)->VectorIndexOf(value);
                ((ECBase::ECDynArray<void*>*)&unkA4)->RemoveAtSwap(idx);
                unkD4.erase(&work.erased,work.find.it);
                if (value != 0) {
                    delete value;
                }
            }
        }
        ((std::vector<Param*>&)unkA4).push_back(parameter);
    }
}

// From src/Rendering/0x0050BEE0_Graphics_MaterialPassTemp_AddEffectStage.cpp
// FUNCTION: 0x0050BEE0
void Graphics::MaterialPassTemp::AddEffectStage(void* id)
{
    effectStages.push_back(id);
}

// From src/Rendering/0x0050C3F0_Graphics_MaterialPassTemp_MaterialPassTemp.cpp
// FUNCTION: 0x0050C3F0
Graphics::MaterialPassTemp::MaterialPassTemp() : MaterialBuilderTemp(0x10), unk94(0), unkA4(0), unkB4(0), unkC4(0)
{
    std::_Tree* t = &unkD4;
    t->head = t->_Buynode();
    t->head->isNil = 1;
    t->head->a4 = t->head;
    t->head->a0 = t->head;
    t->head->a8 = t->head;
    t->size = 0;
    t->unk10 = 0;
    unkE8 = 0;
}

// From src/Rendering/0x0050C510_Graphics_MaterialPassTemp_MaterialPassTemp.cpp
// FUNCTION: 0x0050C510
Graphics::MaterialPassTemp::~MaterialPassTemp()
{
    std::_Tree* t = &unkD4;
    void* lastNode = t->head;
    void* firstNode = *(void**)lastNode;
    int retIter[2];
    t->erase(retIter, t, firstNode, t, lastNode);
    void* head = t->head;
    operator_delete(head);
    t->head = 0;
    t->unk8 = 0;
}

