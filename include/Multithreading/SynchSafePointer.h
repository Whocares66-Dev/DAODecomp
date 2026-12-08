#pragma once
namespace Graphics { class Texture; }

namespace Multithreading
{
// A pointer registered with the target's SynchSafePointerList (the target's
// virtual SynchSafePointerListBase), strong or weak. 8 bytes: the target, then
// the weak byte. Members are out of line per T (one copy per instantiation,
// often folded); the addresses are one instance each.
template <class T> class SynchSafePointer
{
  public:
    T *target;
    bool weak;
    SynchSafePointer(T *object = 0);              // 0x00534A70 (registers this holder with the object's
                                                  // list; a null object registers nothing)
    void CopyFrom(const SynchSafePointer &other); // 0x004F71A0
    void Release();                               // 0x00538F30
    void MakeWeak();                              // 0x004FA0E0 (sets the weak byte and releases the strong count)
    void MakeStrong();                            // 0x004FD450 (the +0x30 family), 0x00572810 (the +4 family): a
                                                  // weak pointer becomes strong and acquires the strong count
    T *Get();                                     // 0x004621C0 (folded: mov eax,[ecx])
    bool operator==(const SynchSafePointer &other) const; // 0x00569130
    __forceinline bool IsValid() const
    {
        return target != 0;
    }
    SynchSafePointer(const SynchSafePointer &other)
    {
        CopyFrom(other);
    }
    SynchSafePointer &operator=(const SynchSafePointer &other); // 0x004F4710 (the address library:
                                                                // ResourceHandle::operator=)
    // 0x00458420 (the address library: General::SafePointer::Assign): unregisters
    // from the old target, registers a strong holder with the new one
    // (Object::ClearMorph 0x0054ECA0 clears morphRef through it)
    SynchSafePointer &operator=(T *object);
    ~SynchSafePointer();
};
template <> SynchSafePointer<Graphics::Texture>::SynchSafePointer(Graphics::Texture *object);
template <> SynchSafePointer<Graphics::Texture>::~SynchSafePointer();
template <> bool SynchSafePointer<Graphics::Texture>::operator==(const SynchSafePointer &other) const; // 0x00569130 (Morph.cpp)
} // namespace Multithreading

// Get's body is visible to its callers (defined outside the class, so /Ob1
// keeps the call to 0x004621C0): with it, Object::AddMorphTargets 0x0054EE40
// allocates its registers as the exe does; declared only, it does not.
template <class T> T *Multithreading::SynchSafePointer<T>::Get()
{
    return target;
}
