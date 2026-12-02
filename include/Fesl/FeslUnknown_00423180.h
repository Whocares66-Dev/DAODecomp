#pragma once

namespace Fesl
{

class FeslUnknown_0041F960;
struct FeslUnknown_00420780;
struct MemberCallback;
struct LegacyCommand;

// Abstract interface, vftable 0x00AE1B54.
class FeslUnknown_00423180
{
  public:
    // Inline: only the scalar deleting destructor 0x00423180 and ~TransactorImpl (0x0042EFF0) have its body.
    virtual ~FeslUnknown_00423180()
    {
    }
    virtual void FUN_00430430(FeslUnknown_0041F960 *request, FeslUnknown_0041F960 *response, unsigned timeout) = 0;
    virtual void FUN_004305B0(FeslUnknown_0041F960 *request, const MemberCallback &callback, void *context,
                              unsigned timeout) = 0;
    virtual int FUN_00430720(FeslUnknown_0041F960 *request) = 0;
    virtual void FUN_00424EC0(int a, int b, int c, int d) = 0;
    virtual int FUN_00430A30(FeslUnknown_0041F960 *request) = 0;
    virtual void FUN_00424FC0(FeslUnknown_00420780 *key, const int *data, int value) = 0;
    virtual void FUN_00424F80(const LegacyCommand *command, void(__cdecl *callback)(void *, void *), void *context) = 0;
    virtual void FUN_0042E340(int value) = 0;
};

} // namespace Fesl
