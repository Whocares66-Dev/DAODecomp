#ifndef INPUT_INPUTBINDING_H
#define INPUT_INPUTBINDING_H

class InputBinding
{
  public:
    InputBinding();
    InputBinding(int key);
    InputBinding(int key1, int key2);

    int *FirstKey(int *out);
    int *SecondKey(int *out);

    int unk0;
    int unk4;
    unsigned char unk8;
    unsigned char unk9;
};

#endif
