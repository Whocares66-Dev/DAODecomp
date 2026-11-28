#pragma once
// Umbra::Camera: a class of umbra.dll, which the exe imports (no code or layout
// here). Every member the exe calls is an import thunk (jmp through the import
// table, 0x00A1C66C..0x00A1C6A8) whose imported name gives the signature
// (thiscall, QAE/QBE; create is a static, SA):
//   ?setParameters@Camera@Umbra@@QAEXHHIMM@Z            void setParameters(int,
//   int, unsigned int, float, float)  0x00ADA7D8
//   ?setCell@Camera@Umbra@@QAEXPAVCell@2@@Z              void setCell(Cell*)
//   0x00ADA7E4 ?resolveVisibility@Camera@Umbra@@QBEXPAVCommander@2@HM@Z  void
//   resolveVisibility(Commander*, int, float) const  0x00ADA7F0
//   ?setFrustum@Camera@Umbra@@QAEXABUFrustum@2@@Z        void setFrustum(const
//   Frustum&)                           0x00ADA7F4
//   ?setCameraToCellMatrix@Camera@Umbra@@QAEXABVMatrix4x4@2@@Z  void
//   setCameraToCellMatrix(const Matrix4x4&)     0x00ADA7D0
//   ?setBitMask@Camera@Umbra@@QAEXI@Z                    void
//   setBitMask(unsigned int)                             0x00ADA7C8
//   ?create@Camera@Umbra@@SAPAV12@XZ                     static Camera*
//   create()                                   0x00ADA7C4
// Opaque: no member, size or vftable is visible in the exe, so none is
// declared; hold it by pointer only. The exe releases a camera through
// Umbra::ReferenceCount::release, but nothing in it proves the base, so none is
// declared.
#include "Umbra/Frustum.h" // the import name says `struct Frustum`; that header declares it as a class (same layout)

namespace Umbra
{
class Cell;
class Commander;
class Matrix4x4;

class Camera
{
  public:
    void setParameters(int width, int height, unsigned int flags, float nearPlane,
                       float farPlane); // 0x00A1C66C (imported)
    void setCell(Cell *cell);           // 0x00A1C672 (imported)
    void resolveVisibility(Commander *commander, int flags,
                           float time) const;            // 0x00A1C684 (imported)
    void setFrustum(const Frustum &frustum);             // 0x00A1C68A (imported)
    void setCameraToCellMatrix(const Matrix4x4 &matrix); // 0x00A1C696 (imported)
    void setBitMask(unsigned int mask);                  // 0x00A1C6A2 (imported)
    static Camera *create();                             // 0x00A1C6A8 (imported)
};
} // namespace Umbra
