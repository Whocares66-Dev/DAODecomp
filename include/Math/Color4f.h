#pragma once
// Math::Color4f: 16-byte RGBA float color (used by
// Graphics::TemplateShaderParam<Math::Color4f>, etc.).
namespace Math
{
class Color4f
{
  public:
    Color4f() : r(0.0f), g(0.0f), b(0.0f), a(0.0f)
    {
    }
    float r;
    float g;
    float b;
    float a;
};
} // namespace Math
