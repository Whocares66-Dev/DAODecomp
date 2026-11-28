#pragma once
// Umbra::Cell: a class of umbra.dll, imported by the exe (no code or layout
// here). Both members the exe calls are import thunks whose names give the
// signatures:
//   ?setCellToWorldMatrix@Cell@Umbra@@QAEXABVMatrix4x4@2@@Z  void
//   setCellToWorldMatrix(const Matrix4x4&)  0x00ADA768 (thunk 0x00A1C744)
//   ?create@Cell@Umbra@@SAPAV12@XZ                           static Cell*
//   create()                      0x00ADA76C (thunk 0x00A1C74A)
// Opaque: no member, size or vftable is visible in the exe, so none is
// declared; hold it by pointer only.
namespace Umbra
{
class Matrix4x4;

class Cell
{
  public:
    void setCellToWorldMatrix(const Matrix4x4 &matrix); // 0x00A1C744 (imported)
    static Cell *create();                              // 0x00A1C74A (imported)
};
} // namespace Umbra
