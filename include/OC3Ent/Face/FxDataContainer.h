#pragma once
// OC3Ent::Face::FxDataContainer: a user-data holder FaceFX objects inherit
// (RTTI lists it among FxAnim's and FxAnimCurve's bases); 4 bytes, no virtuals.
// Its constructor is the folded 0x00451780 (clears the dword) and its copy
// constructor the folded 0x00A12A40 (copies the dword): FxAnim::FxAnim
// 0x00A0D270 calls 0x00451780 on +8, the copy constructor 0x00A0D020 calls
// 0x00A12A40 on +8.
namespace OC3Ent
{
namespace Face
{
class FxDataContainer
{
  public:
    FxDataContainer();                             // 0x00451780
    FxDataContainer(const FxDataContainer &other); // 0x00A12A40

    void *userData; // +0x0
};
} // namespace Face
} // namespace OC3Ent

typedef char FxDataContainer_size[sizeof(OC3Ent::Face::FxDataContainer) == 4 ? 1 : -1];
