#pragma once
// Animation::ProceduralController: the interface of the controllers that drive
// one value over time (a light's flicker): a destructor and a pure Update
// (vftable 0x00B267BC), no data.
namespace Animation
{
class ProceduralController
{
  public:
    virtual ~ProceduralController()
    {
    }
    virtual void Update(double delta) = 0;
};
} // namespace Animation
