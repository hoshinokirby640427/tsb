#pragma once
#include "pch.hpp"

class mlang
{
private:
protected:
public:
    mlang() {};
    virtual std::uint32_t code_aarch(){return 0x00000000;};
};

class mov_to_w0 : public mlang
{
// w0 = imm
private:
    std::uint16_t imm;
protected:
public:
    mov_to_w0(std::uint16_t b):imm(b){};
    std::uint32_t code_aarch(){return (0x52800000 | (imm << 5));};
};

class mov_to_w1 : public mlang
{
// w1 = imm
private:
    std::uint16_t imm;
protected:
public:
    mov_to_w1(std::uint16_t b):imm(b){};
    std::uint32_t code_aarch(){return (0x52800000 | (imm << 5) | 1);};
};

class add : public mlang
{
// w0 = w0 + w1
private:
protected:
public:
    add(){};
    std::uint32_t code_aarch(){return 0x0b010000;};
};

class sub : public mlang
{
// w0 = w0 - w1
private:
protected:
public:
    sub(){};
    std::uint32_t code_aarch(){return 0x4b010000;};
};

class mul : public mlang
{
// w0 = w0 * w1
private:
protected:
public:
    mul(){};
    std::uint32_t code_aarch(){return 0x1b017c00;}
};

class store_w0 : public mlang
{
// str w0, [sp, #index*4]
private:
    int offset;
protected:
public:
    store_w0(int index):offset(index*4){};
    std::uint32_t code_aarch(){return (0xb90003e0 | (((offset >> 2) & 0xFFF) << 10));};
};

class load_w0 : public mlang
{
// ldr w0, [sp, #index*4]
private:
    int offset;
protected:
public:
    load_w0(int index):offset(index*4){};
    std::uint32_t code_aarch(){return (0xb94003e0 | (((offset >> 2) & 0xFFF) << 10));};
};

class load_w1 : public mlang
{
// ldr w1, [sp, #index*4]
private:
    int offset;
protected:
public:
    load_w1(int index):offset(index*4){};
    std::uint32_t code_aarch(){return (0xb94003e1 | (((offset >> 2) & 0xFFF) << 10));};
};

class cmp_w0_w1 : public mlang
{
//  cmp w0  w1
private:
protected:
public:
    cmp_w0_w1(){};
    std::uint32_t code_aarch(){return 0x6b01001f;};
};

class b_ne : public mlang
{
// 条件付きジャンプ: b.ne (Not Equalのときジャンプ)
// offsetは現在の命令からの相対位置（4バイト単位）
private:
    std::int8_t offset;
protected:
public:
    b_ne(std::int8_t o): offset(o){};
    void update_offset(std::int8_t o){offset=o;};
    std::uint32_t code_aarch()
    {
        uint32_t imm19 = (offset & 0x7FFFF) << 5;
        return (0x54000001 | imm19);
    };
};

class b_label : public mlang
{
// 無条件ジャンプ: b
private:
    std::int32_t offset;
protected:
public:
    b_label(std::int32_t o): offset(o){};
    void update_offset(std::int32_t o){offset=o;};
    std::uint32_t code_aarch()
    {
        uint32_t imm26 = (offset & 0x3FFFFFF);
        return (0x14000000 | imm26);
    };
};

