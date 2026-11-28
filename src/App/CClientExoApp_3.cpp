#include "Resources.h" // verified class header (tools/adopt.py)

namespace GUI
{
class DragonAgeGUISystem
{
  public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void vfunc4();
    virtual void vfunc5();
    virtual bool vfunc6();
};
} // namespace GUI

class CClientExoApp
{
  public:
    char pad0[0x158];
    GUI::DragonAgeGUISystem *guiSystem;

    bool InitializeGUISounds();
};

// best attempt, score 4 (0 = match), GPT-6.1 Sol (Codex): NAME: 0x005D4550
// Resources::BuildModulePath cannot be right because all its callers pass
// CClientExoApp this in ecx, including three calls inside
// CClientExoApp::LoadModule; declaring it as CClientExoApp::BuildModulePath
// yields all 217 bytes and the EH handler exactly, score 4 solely for this name
// mismatch at +0x6d. A namespace free stdcall declaration drops mov ecx,edi at
// +0x6a and swaps alias/this registers; free __thiscall is rejected by VC8
// C3865. This is an ordinary unused-this member, not evidence of LTCG. wchar_t
// buffer[8] in the 28-byte wstring stand-in enables the exact GS/EH frame, NRVO
// flag and output-pointer slot; corrected buffer offset to +4 and removed dead
// source flag. Checked inherited int-padding candidate (75), buffer stand-in
// (111), volatile alias (174), pointer/reference/restrict and return type
// changes (111); member declaration is byte-identical. No invented Resources
// class or base used; address-library class/name correction is required. One
// compiler-error check included in 10.

// The string comparison routine is absent from the shared string declaration.
class ModuleAliasComparison
{
  public:
    bool FUN_004C0E80(const wchar_t *) const;
};

extern const wchar_t DAT_00ADEF14[];

class ModuleResourceManager
{
  public:
    char pad0[0x60];
    ECBase::ECString loadedModuleName;
};

class ModuleFolderApp
{
  public:
    char pad0[0xc0];
    ModuleResourceManager *moduleResourceManager;

    ECBase::ECString BuildModuleFolder(const ECBase::ECString &alias, int module);
};

// From src/App/0x005D44F0_CClientExoApp_InitializeGUISounds.cpp
// FUNCTION: 0x005D44F0
bool CClientExoApp::InitializeGUISounds()
{
    return guiSystem->vfunc6();
}

// From src/App/0x005D5CF0_CClientExoApp_BuildModuleFolder.cpp
// FUNCTION: 0x005D5CF0
ECBase::ECString ModuleFolderApp::BuildModuleFolder(const ECBase::ECString &alias, int module)
{

    ECBase::ECString result;
    ModuleResourceManager *m = moduleResourceManager;
    if (m != 0)
    {
        typedef ECBase::ECString (ModuleFolderApp::*ModulePathCall)(const ECBase::ECString &, unsigned char);
        union ModulePathEntry {
            ECBase::ECString(__stdcall *entry)(const ECBase::ECString &, unsigned char);
            ModulePathCall member;
        } path = {&Resources::BuildModulePath};
        result = (this->*path.member)(m->loadedModuleName, module);
        if (reinterpret_cast<const ModuleAliasComparison &>(alias).FUN_004C0E80(DAT_00ADEF14))
        {
            result.append(ECFileAccess::Aliases::Get()->Find(alias));
        }
        else
        {
            result.append(L"\\");
        }
    }
    return result;
}
