#pragma once
#include <vector>
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "Graphics/IMemoryFootprint.h"
#include "Multithreading/SynchSafePointerList.h"

namespace Graphics
{
class MemoryFootprintTally;
class MaterialSemantic;

// A material: its semantics, the default one and its name. 0x78 bytes
// (GetMemoryFootprint 0x00503410 counts 0x78): IMemoryFootprint's vftable at +0
// (0x00AF4210), SynchSafePointerList<Material>'s vbtable at +4 (0x00AF4248),
// the virtual SynchSafePointerListBase at +0x40 (its vftable 0x00AF4204).
// Constructor 0x00503780, destructor 0x00503860.
class Material : public Multithreading::SynchSafePointerList<Material>, public IMemoryFootprint
{
  public:
    Material();
    virtual ~Material();
    virtual void GetMemoryFootprint(int *systemBytes,
                                    int *otherBytes);               // slot 1, 0x00503410
    virtual ECBase::ECString *GetName();                            // slot 2, 0x004FE8F0
    virtual int GetSerial();                                        // slot 3, 0x004F6A90
    virtual ECBase::ECDynArray<MaterialSemantic *> *GetSemantics(); // slot 4 (+0x10)
    virtual MaterialSemantic *GetDefaultSemantic();                 // slot 5, 0x0096BDF0
    virtual MaterialSemantic *FindSemanticByName(const ECBase::ECString *name);                   // slot 6, 0x00503140
    virtual bool IsValid();                                         // slot 7 (+0x1C)
    virtual void VisitPassShaders(MemoryFootprintTally *tally);     // slot 8, 0x005034C0
    virtual void AddSemantic(MaterialSemantic *semantic);           // slot 9, 0x00503520
    virtual void SetName(const ECBase::ECString &name);             // slot 10, 0x0057F630
    virtual bool SetDefaultSemantic(MaterialSemantic *semantic);    // slot 11, 0x00503110
    virtual bool Validate();                                        // slot 12, 0x00503240
    virtual void DeleteSemantics();                                 // slot 13, 0x005035E0
    MaterialSemantic *FindSemanticById(int id);                                 // 0x005031C0
    void RebindPasses();                                            // 0x005032D0
    void SelectTechniques();                                        // 0x005033B0

    static ECBase::ECString s_defaultSemanticName; // 0x00C31108
    static int s_nextSerial;                       // 0x00C310EC

    ECBase::ECDynArray<MaterialSemantic *> semantics; // +0x08
    MaterialSemantic *defaultSemantic;                // +0x18
    ECBase::ECString name;                            // +0x1C
    bool isValid;                                     // +0x38
    int serial;                                       // +0x3C
};
} // namespace Graphics
