#pragma once

namespace Graphics {

#if !defined(DAO_DECL_MATERIALBUILDERTEMP) || defined(MaterialBuilderTemp) || defined(std) || defined(ECBase)
#if !defined(MaterialBuilderTemp) && !defined(std) && !defined(ECBase)
#define DAO_DECL_MATERIALBUILDERTEMP
#endif
class MaterialBuilderTemp {
public:
    MaterialBuilderTemp(unsigned int kind);
    virtual ~MaterialBuilderTemp();
    virtual void Build() = 0;
    virtual void ReadAttributes(const wchar_t** attributes) = 0;
    virtual unsigned int GetKind() { return kind; }
    unsigned int kind;
};
#endif


#if !defined(DAO_DECL_MATERIALUNKNOWNTEMP) || defined(MaterialUnknownTemp) || defined(std) || defined(ECBase)
#if !defined(MaterialUnknownTemp) && !defined(std) && !defined(ECBase)
#define DAO_DECL_MATERIALUNKNOWNTEMP
#endif
class MaterialUnknownTemp : public MaterialBuilderTemp {
public:
    MaterialUnknownTemp() throw();
    virtual void Build() {}
    virtual void ReadAttributes(const wchar_t** attributes) {}
};
#endif

}




