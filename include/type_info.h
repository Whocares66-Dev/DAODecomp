#pragma once

class type_info
{
  public:
    virtual ~type_info(); // slot 0, 0x008E0DD9
    static void __cdecl _Type_info_dtor(void *self);
    int name;      // +0x4 own, 1 files [type?]; also: ? _m_data (used, 1783 files)
    int _m_d_name; // +0x8 used, 1783 files [type?]
};
