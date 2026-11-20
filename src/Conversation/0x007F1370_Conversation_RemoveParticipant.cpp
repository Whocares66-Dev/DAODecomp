namespace std {
template<class T> class vector {
public:
    int unk0;
    T* first;
    T* last;
    T* end;
    inline unsigned int size() const {
        return first == 0 ? 0u : (unsigned int)(last - first);
    }
    void erase(unsigned int index);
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
    bool ReleaseParticipant(unsigned int objectId);
    void RemoveParticipant(unsigned int creatureId);
    template<class T> struct VectorAtOrEmpty {
        static T s_empty;
        static inline T& At(std::vector<T>& v, unsigned int i) {
            if (i < v.size())
                return ((T* volatile&)v.first)[i];
            return s_empty;
        }
    };
};

template<class T> T Conversation::VectorAtOrEmpty<T>::s_empty;

// FUNCTION: 0x007F1370
void Conversation::RemoveParticipant(unsigned int creatureId)
{
    ReleaseParticipant(creatureId);
    for (unsigned int i = 0; i < participants.size(); ++i) {
        if (VectorAtOrEmpty<Participant>::At(participants, i).objectId == creatureId)
            participants.erase(i);
    }
}
