#pragma once
// Umbra::ReferenceCount: a class of umbra.dll, which the exe imports (it has no
// code or layout here). The three methods the exe calls are import thunks
// (0x00A1C69C, 0x00A1C720, 0x00A1C738: jmp through the import table), whose
// imported names give the signatures: ?release@ReferenceCount@Umbra@@QBE_NXZ
// (bool release() const, import slot 0x00ADA7CC),
// ?getUserPointer@ReferenceCount@Umbra@@QBEPAXXZ (void* getUserPointer() const,
// 0x00ADA7F8), ?setUserPointer@ReferenceCount@Umbra@@QAEXPAX@Z (void
// setUserPointer(void*), 0x00ADA760). Opaque: no member, size or vftable is
// visible in the exe, so none is declared; hold it by pointer only.
namespace Umbra
{
class ReferenceCount
{
  public:
    bool release() const;                   // 0x00A1C69C (imported)
    void *getUserPointer() const;           // 0x00A1C720 (imported)
    void setUserPointer(void *userPointer); // 0x00A1C738 (imported)
};
} // namespace Umbra
