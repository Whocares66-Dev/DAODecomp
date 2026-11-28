// Candidate for 0x0069A600 CCObject::DispatchAnimationEvents.

extern "C" void __cdecl _invalid_parameter_noinfo(void);
namespace ECBase
{
struct unk_ptr
{
    void *p;
    operator void *() const
    {
        return p;
    }
};
template <class T> class ECDynArray
{
  public:
    int unk0;
    T *first;
    T *last;
    int unkC;
    unsigned int Size() const
    {
        return first == 0 ? 0 : (unsigned int)(last - first);
    }
    T &operator[](unsigned int i)
    {
        if (!(i < Size()))
            _invalid_parameter_noinfo();
        return first[i];
    }
    T *At(unsigned int index)
    {
        if (index < Size())
            return &(*this)[index];
        return &s_default;
    }
    static T s_default;
    ECDynArray(unsigned int count);
    ~ECDynArray();
    void DeleteAll(char freeStorage);
};
} // namespace ECBase

namespace Animation
{
class AnimationManager
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void PlayEvents(unsigned int owner, ECBase::ECDynArray<ECBase::unk_ptr> &events, bool flag);
    static AnimationManager *Get();
};
} // namespace Animation

namespace SmartData
{
class Attribute
{
  public:
    int pad[4];
    __declspec(noinline) unsigned int Get()
    {
        return pad[0];
    }
};
} // namespace SmartData

class CCObject
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual bool OnAnimationEvent(void *event, bool skip);
    SmartData::Attribute attr4;
    void DispatchAnimationEvents(bool soundOnly);
};

// FUNCTION: 0x0069A600
void CCObject::DispatchAnimationEvents(bool soundOnly)
{
    static ECBase::ECDynArray<ECBase::unk_ptr> s_events(0);
    Animation::AnimationManager::Get()->PlayEvents(attr4.Get(), s_events, true);
    for (unsigned int i = 0; i < s_events.Size(); ++i)
    {
        this->OnAnimationEvent(*s_events.At(i), soundOnly);
    }
    s_events.DeleteAll(0);
}
