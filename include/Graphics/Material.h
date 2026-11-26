#pragma once
#include <vector>
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "Graphics/IMemoryFootprint.h"
#include "Multithreading/SynchSafePointerList.h"

namespace Graphics {
class MaterialSemantic;

// A material: its semantics, the default one and its name. 0x78 bytes (GetMemoryFootprint 0x00503410 counts 0x78):
// IMemoryFootprint's vftable at +0 (0x00AF4210), SynchSafePointerList<Material>'s vbtable at +4 (0x00AF4248), the
// virtual SynchSafePointerListBase at +0x40 (its vftable 0x00AF4204). Constructor 0x00503780, destructor 0x00503860.
class Material : public Multithreading::SynchSafePointerList<Material>, public IMemoryFootprint {
public:
    Material();
    virtual ~Material();
    virtual void GetMemoryFootprint(int* systemBytes, int* otherBytes);  // slot 1, 0x00503410
    virtual ECBase::ECString* vf08();                                   // slot 2: the name of the material
    virtual void vf0C();
    virtual ECBase::ECDynArray<MaterialSemantic*>* GetSemantics();       // slot 4 (+0x10)
    virtual void vf14();
    virtual void* FindSemanticByName(void* name);                       // slot 6, 0x00503140
    virtual bool IsValid();                                             // slot 7 (+0x1C)
    virtual void VisitPassShaders(void* device);                         // slot 8, 0x005034C0
    virtual void AddSemantic(MaterialSemantic* semantic);                // slot 9, 0x00503520
    virtual void SetName(const ECBase::ECString& name);                  // slot 10 (MaterialTemp::Build 0x0050B2E0)
    virtual bool SetDefaultSemantic(void* semantic);                     // slot 11, 0x00503110
    virtual bool Validate();                                             // slot 12, 0x00503240
    virtual void DeleteSemantics();                                      // slot 13, 0x005035E0
    void* FindSemanticById(int id);                                      // 0x005031C0
    void RebindPasses();                                                 // 0x005032D0
    void SelectTechniques();                                             // 0x005033B0

    static ECBase::ECString s_defaultSemanticName;                       // 0x00C31108
    static int s_nextSerial;                                             // 0x00C310EC

    ECBase::ECDynArray<MaterialSemantic*> semantics;  // +0x08
    void* unk18;                                      // +0x18, the default semantic
    ECBase::ECString unk1C;                           // +0x1C, the name
    bool unk38;                                       // +0x38, valid
    int serial;                                       // +0x3C
};
}
