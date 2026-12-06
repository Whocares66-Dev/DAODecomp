#include "PCH/ResourcesPCH.h"
#include "Gff4/Template.h"
#include "Gff4/Block.h"
#include "Map.h"

template <class T> struct VectorLayout
{
    void *unk0;
    T *first;
    T *last;
    T *end;
};

// FUNCTION: 0x004DA850 ECBase::ECDynArray<Gff4::Field>::operator==
template bool ECBase::ECDynArray<Gff4::Field>::operator==(const ECBase::ECDynArray<Gff4::Field> &);

// FUNCTION: 0x004DB9D0 Map<unsigned int,Gff4::Block *>::Insert
template __declspec(noinline) bool Map<unsigned int, Gff4::Block *>::Insert(const unsigned int &, Gff4::Block *const &);

// FUNCTION: 0x004DBA00 ECBase::ECDynArray<Gff4::Field>::operator=
template ECBase::ECDynArray<Gff4::Field> &ECBase::ECDynArray<Gff4::Field>::operator=(
    const ECBase::ECDynArray<Gff4::Field> &);

// FUNCTION: 0x004DBA20 ECBase::ECDynArray<Gff4::Template>::IndexOf
template int ECBase::ECDynArray<Gff4::Template>::IndexOf(const Gff4::Template &);

// FUNCTION: 0x004DBDE0 ECBase::ECDynArray<Gff4::Field>::ECDynArray
template ECBase::ECDynArray<Gff4::Field>::ECDynArray(const ECBase::ECDynArray<Gff4::Field> &);

// FUNCTION: 0x004DE340 ECBase::ECDynArray<Gff4::Template>::ECDynArray
template ECBase::ECDynArray<Gff4::Template>::ECDynArray(const ECBase::ECDynArray<Gff4::Template> &);

// FUNCTION: 0x004DE3A0 ECBase::ECDynArray<Gff4::Template>::operator=
template ECBase::ECDynArray<Gff4::Template> &ECBase::ECDynArray<Gff4::Template>::operator=(
    const ECBase::ECDynArray<Gff4::Template> &);

// FUNCTION: 0x004DECD0 ECBase::ECDynArray<Gff4::Template>::ECDynArray
template ECBase::ECDynArray<Gff4::Template>::ECDynArray(unsigned int);

// FUNCTION: 0x004DED50 ECBase::ECDynArray<Gff4::Template>::Clear
template void ECBase::ECDynArray<Gff4::Template>::Clear(bool);

// folds with 0x008676D0, which D3DGraphicsDriverManager's object emits first (ECDynArray<DisplayModeEntry>)
template ECBase::ECDynArray<Gff4::Field>::ECDynArray(unsigned int);
