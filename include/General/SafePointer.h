#pragma once

// General::SafePointer<T>: a counted reference to a T that derives from
// General::SafePointerList<T> (at offset 0: every member passes the target
// itself as the list's this). {target +0, weak +4}, 8 bytes. A separate family
// from Multithreading::SynchSafePointer (whose targets hold their list through
// a virtual base). One instantiation in the exe, on
// Renderer::ObjectNodeLightReference, with RTTI for its list (vftable
// 0x00AE7BE0):
//   SafePointer(T*)                 0x00462CC0  target, weak = 0,
//   AddReference(this, 0) SafePointer(const SafePointer&) 0x004629E0  (guards
//   against itself) weak, target, AddReference(this, weak) operator=(const
//   SafePointer&)   0x00462A10  RemoveReference(this, weak) on the old, then as
//   the copy operator=(T*)                   0x00462CE0  RemoveReference(this,
//   weak) on the old, weak = 0, AddReference(this, 0) Reset() 0x00462920
//   RemoveReference(this, weak), target = 0 MakeWeak() 0x0046A5E0  weak = 1,
//   ReleaseStrongReference on a strong target
// All of them are calls in the exe; the destructor is inline (Reset), as
// LightSlot's owners show. The bodies are in General/SafePointerBodies.h for
// the units that instantiate them.
namespace General
{

template <class T> class SafePointerList;

template <class T> class SafePointer
{
  public:
    T *target;          // +0
    unsigned char weak; // +4

    SafePointer(T *p = 0);
    SafePointer(const SafePointer &other);
    ~SafePointer()
    {
        Reset();
    }
    SafePointer &operator=(const SafePointer &other);
    SafePointer &operator=(T *p);
    void Reset();
    void MakeWeak();
    __declspec(noinline) T *Get() // 0x004621C0: mov eax,[ecx]; ret (folded, Stub::GetDword_0x0)
    {
        return target;
    }
};

} // namespace General
