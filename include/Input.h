#pragma once
// Input, 0x4C bytes: the input singleton. Input::Get 0x00891C30 allocates it
// (0x00891C5A push 0x4C; call 0x00413660 (operator new)) and builds it with the
// constructor 0x00891BC0; the pointer is kept in 0x00C3B8E4. No RTTI, no
// virtual functions. Input is one class, not a namespace: its nested types (the
// library's Input::Binding, Input::BindingList, Input::DeviceStates,
// Input::StateAnswer, Input::InputNameTable) are declared here and defined in
// their own headers (include/Input/*.h) as `class Input::Name { ... }`; the
// functions the library puts under Input:: are its members, the ones without
// `this` static.
#include "ECBase/ECDynArray.h"
#include "ECBase/ECHashMap.h"
#include "ECBase/ECString.h"
#include "Core/ListQueue.h"
#include "Input/InputBinding.h"

class Input
{
  public:
    // The element of the binding array (12 bytes: the library names its
    // constructors InputBinding::InputBinding 0x00891090/0x008910A0/0x008910C0
    // and the array's default element ECDynArray<Input::Binding>::s_default is
    // built by 0x00891090).
    class Binding : public ::InputBinding
    {
      public:
        Binding()
        {
        }
        Binding(int key) : ::InputBinding(key)
        {
        }
        Binding(int key1, int key2) : ::InputBinding(key1, key2)
        {
        }
    };
    // The indices of the bindings of one input id: a Core::ListQueue<unsigned
    // int> (0x10 bytes: the map's value, whose default is built by the hash_map
    // constructor 0x00891B40).
    class BindingList : public Core::ListQueue<unsigned int>
    {
      public:
        BindingList() : Core::ListQueue<unsigned int>(0)
        {
        }
    };
    class DeviceStates;   // include/Input/DeviceStates.h
    class StateAnswer;    // include/Input/StateAnswer.h
    class InputNameTable; // include/Input/InputNameTable.h

    Input();             // 0x00891BC0
    static Input *Get(); // 0x00891C30

    int IsKeyValidForBinding(int *index, unsigned int *word); // 0x00891100
    void Bind(int *key, int input);                           // 0x00891170
    int AppendBinding(int *key,
                      int *input);                           // input: the id           // 0x00892210
    int AppendBindingPair(int *key1, int *key2, int *input); // 0x008922A0
    bool IsDown(int *key);                                   // 0x00892340
    bool IsDown(const int &key);                             // 0x00892340
    int IntValue(int *key);                                  // 0x008924F0
    float FloatValue(int *key);                              // 0x008925B0
    int *AxisPair(int *out, int *key);                       // 0x00892670
    int *AxisPair(int *out, const int &key);                 // 0x00892670

    static void __stdcall AddMapperEntry(unsigned int *key, unsigned int *state, void *text,
                                         unsigned char *flag); // 0x00892820
    static void __stdcall BindWithModifierVariants(unsigned int *key, int *input,
                                                   char flag); // 0x00892850
    static void __stdcall BindPairWithModifierVariants(unsigned int *key1, int *key2, int *input,
                                                       char flag); // 0x00892DC0
    static void __stdcall AddBinding(int *key, int *input);        // 0x008937D0
    static void __stdcall AddBindingPair(int *key1, int *key2,
                                         int *input); // 0x008937F0

    static void AllowModes(const ECBase::ECString &text, const ECBase::ECString *names,
                           unsigned int count); // 0x006DC880
    static void __cdecl AllowInputModes(unsigned int *input, const ECBase::ECString *names,
                                        unsigned int count); // 0x006DC8C0
    static void __cdecl AllowInputModes(const unsigned int &input, const ECBase::ECString *names,
                                        unsigned int count); // 0x006DC8C0
    static void __cdecl RegisterInputMessages();             // 0x006DC900
    static void __cdecl SetPerformActionKeys();              // 0x006E2FD0
    static void __cdecl RegisterActions();                   // 0x006E30D0
    static void __cdecl SetDefaultKeyBindings();             // 0x006E9510
    static void __cdecl LoadKeyBindings();                   // 0x006EA8F0
    static void __cdecl SaveKeyBindings();                   // 0x006EA970
    static void __cdecl ResetKeys();                         // 0x006EA9F0
    static void __cdecl RegisterInputNames();                // 0x00895F10

    static bool s_actionsRegistered; // 0x00C35A30

    ECBase::ECDynArray<Binding> bindings;    // +0x00: ctor 0x00891BC0 (ECDynArray<Binding>(unsigned)
                                             // 0x008918E0)
    ECBase::ECHashMap<int, BindingList> map; // +0x10, 0x3C bytes: binding indices by input id (operator[]
                                             // 0x00892130)
};
typedef char Input_size_must_be_0x4C[sizeof(Input) == 0x4C ? 1 : -1];
