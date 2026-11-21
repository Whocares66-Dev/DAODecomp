class GFxCharacterDef;

class __declspec(novtable) GRefCountBaseImpl {
public:
    virtual ~GRefCountBaseImpl() throw();
    int pad04[3];
};

template<class T>
class __declspec(novtable) GRefCountBase : public GRefCountBaseImpl {};

struct GFxLogConstants {
    unsigned value;
    GFxLogConstants(const GFxLogConstants& other) : value(other.value) {}
};

template<class T>
class __declspec(novtable) GFxLogBase {
public:
    virtual ~GFxLogBase() throw();
};

class __declspec(novtable) GFxCharacter : public GRefCountBase<GFxCharacter>,
                                          public GFxLogBase<GFxCharacter> {
public:
    GFxCharacter(GFxCharacter* parent, GFxLogConstants constants) throw();
    __forceinline GFxCharacter(const GFxLogConstants& constants, GFxCharacter* parent) throw();
    int pad14[22];
};

class GFxGenericCharacter : public GFxCharacter {
public:
    GFxGenericCharacter(GFxCharacterDef* definition, GFxCharacter* parent, GFxLogConstants constants);
    GFxCharacterDef* unk6C;
};

// Forward the value through an ordinary inline call so VC8 constructs its copy in the argument slot.
static __forceinline void ConstructCharacter(GFxCharacter* target, GFxCharacter* parent,
                                            const GFxLogConstants& constants) throw()
{
    target->GFxCharacter::GFxCharacter(parent, constants);
}

__forceinline GFxCharacter::GFxCharacter(const GFxLogConstants& constants, GFxCharacter* parent) throw()
{
    ConstructCharacter(this, parent, constants);
}

// Constructs the character with its parent and stores its character definition.
// FUNCTION: 0x0097BE70
GFxGenericCharacter::GFxGenericCharacter(GFxCharacterDef* definition, GFxCharacter* parent,
                                         GFxLogConstants constants)
    : GFxCharacter(constants, parent), unk6C(definition)
{
}
