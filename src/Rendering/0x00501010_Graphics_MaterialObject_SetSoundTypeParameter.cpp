namespace std { template<class K,class V> struct map { V& operator[](const K& key); }; }
namespace Graphics {
struct MaterialParameterNames {
    static MaterialParameterNames* Get();
    unsigned int GetOrAddId(unsigned int name);
};
struct MaterialObject {
    char pad[0xE4];
    std::map<unsigned int,unsigned int> soundTypeDefaults;
    void SetSoundTypeParameter(unsigned int name, unsigned int value);
};
}
// FUNCTION: 0x00501010
void Graphics::MaterialObject::SetSoundTypeParameter(unsigned int name, unsigned int value)
{
    MaterialParameterNames* names = MaterialParameterNames::Get();
    name = names->GetOrAddId(name);
    soundTypeDefaults[name] = value;
}
