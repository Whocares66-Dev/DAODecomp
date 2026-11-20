namespace ECBase { template<class T> class ECDynArray { }; }
namespace std {
template<class T> class vector {
public:
    int pad[4];
    vector(unsigned int) throw();
};
}
class MessageRegistry {
public:
    std::vector<ECBase::ECDynArray<void*> > rows;
    int nextClassId;
    int pad14;
    int unk18;
    int unk1C;
    int unk20;
    int unk24;
    MessageRegistry();
};
// FUNCTION: 0x004D9170
MessageRegistry::MessageRegistry()
    : rows(0), nextClassId(0), unk18(0), unk1C(0), unk20(0), unk24(0)
{
}
