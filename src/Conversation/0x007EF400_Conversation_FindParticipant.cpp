extern "C" void __cdecl _invalid_parameter_noinfo(void);

namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    inline unsigned int size() const {
        return (first == 0 ? 0 : last - first);
    }
    inline T& operator[](unsigned int pos) {
        if (!(pos < size()))
            _invalid_parameter_noinfo();
        return *(first + pos);
    }
};
}

class Conversation {
public:
    struct Participant {
        unsigned int objectId;
        int pad[4];
    };
    char pad0[0x70];
    std::vector<Participant> participants;
    void* FindParticipant(int participantId);
    template<class T> struct VectorAtOrEmpty {
        static T s_empty;
        static inline T& At(std::vector<T>& v, unsigned int i) {
            if (i < v.size())
                return v[i];
            return s_empty;
        }
    };
};

template<class T> T Conversation::VectorAtOrEmpty<T>::s_empty;

// FUNCTION: 0x007EF400
void* Conversation::FindParticipant(int participantId)
{
    for (unsigned int i = 0; i < participants.size(); ++i) {
        if (VectorAtOrEmpty<Participant>::At(participants, i).objectId == (unsigned int)participantId)
            return &VectorAtOrEmpty<Participant>::At(participants, i);
    }
    return 0;
}
