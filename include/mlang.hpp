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