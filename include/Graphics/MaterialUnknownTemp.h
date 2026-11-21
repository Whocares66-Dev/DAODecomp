#pragma once
namespace std { class wstring; }
namespace Graphics {
class MaterialBuilderTemp {
public:
    MaterialBuilderTemp(unsigned int kind);
    virtual ~MaterialBuilderTemp();
    virtual void Build() = 0;
    virtual void ReadAttributes(const wchar_t** attributes) = 0;
    virtual unsigned int GetKind() { return kind; }
    unsigned int kind;
};
class MaterialUnknownTemp : public MaterialBuilderTemp {
public:
    MaterialUnknownTemp();
    virtual void Build() {}
    virtual void ReadAttributes(const wchar_t** attributes) {}
};
}




