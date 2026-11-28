// Candidate for 0x0047A700 OnlineFeatures::GetAchievement.

namespace ECBase
{
template <class T> class ECDynArray
{
  public:
    void *At(unsigned int index);
    unsigned int Size() const
    {
        return first == 0 ? 0 : (unsigned int)(last - first);
    }
    int unk0;
    T *first;
    T *last;
};
} // namespace ECBase

class OnlineFeatures
{
  public:
    class Achievement
    {
      public:
        Achievement();
        Achievement(const Achievement &src);
        ~Achievement();
        char pad[0x124];
    };
    void *GetAchievement(void *out, int index);

  private:
    char pad0[0x6ef0];
    ECBase::ECDynArray<Achievement> achievements;
};

// FUNCTION: 0x0047A700
void *OnlineFeatures::GetAchievement(void *out, int index)
{
    volatile int dead = 0;
    if (index >= 0)
    {
        if (index < (int)achievements.Size())
        {
            void *src = achievements.At(index);
            ((Achievement *)out)->Achievement::Achievement(*(Achievement *)src);
            return out;
        }
    }
    Achievement tmp;
    ((Achievement *)out)->Achievement::Achievement(*(Achievement *)&tmp);
    return out;
}
