#pragma once

struct Inner
{
    unsigned int a;
    unsigned int b;
    unsigned int c;
    Inner()
    {
        b = 0;
        a = 0;
        c = 0;
    }
};

class Container12
{
  public:
    Container12();
    ~Container12();
    Inner *data; // +0x0 own, 1 files; also: ? unk0 (used, 2 files)
};
