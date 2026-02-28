#include "mlang.hpp"

binary_op::binary_op(Op o, Reg rd, Reg rn, Reg rm, RegType type = RegType::bit64)
:op(o),rd(rd),rn(rn),rm(rm),type(type)
{}

std::vector<std::uint32_t> binary_op::code_aarch()
{
    uint32_t bin = static_cast<uint32_t>(op);
    if (type == RegType::bit64) bin |= (1U << 31); // 64bitフラグをセット
        
    bin |= ((static_cast<uint8_t>(rm) & 0x1F) << 16) 
        |  ((static_cast<uint8_t>(rn) & 0x1F) << 5) 
        |   (static_cast<uint8_t>(rd) & 0x1F);
    return { bin };
}

cmp_reg::cmp_reg(Reg n, Reg m, RegType type = RegType::bit64)
:rn(n),rm(m),type(type)
{}

std::vector<std::uint32_t> cmp_reg::code_aarch()
{
    // 0x6b00001f は SUBS WZR, Rn, Rm (結果を捨ててフラグのみ更新)
    uint32_t bin = 0x6b00001f | (static_cast<uint32_t>(type == RegType::bit64) << 31);
    bin |= ((static_cast<uint8_t>(rm) & 0x1F) << 16) | ((static_cast<uint8_t>(rn) & 0x1F) << 5);
    return { bin };
}

mov_64::mov_64(Reg d, std::uint64_t v)
:rd(d),value(v)
{}

std::vector<std::uint32_t> mov_64::code_aarch()
{
    std::vector<uint32_t> codes;
    uint8_t r = static_cast<uint8_t>(rd) & 0x1F;
        
    // MOVZ: 指定位置の16bitをロードし他を0にする (0xd2800000)
    codes.push_back(0xd2800000 | (static_cast<uint32_t>(value & 0xFFFF) << 5) | r);
        
    // MOVK: 他のビットを保持したまま16bitを上書き (0xf2800000)
    // hw(ビット21-22)でシフト量 16, 32, 48 を指定
    if (value > 0xFFFF) 
        codes.push_back(0xf2800000 | (1 << 21) | (static_cast<uint32_t>((value >> 16) & 0xFFFF) << 5) | r);
    if (value > 0xFFFFFFFF) 
        codes.push_back(0xf2800000 | (2 << 21) | (static_cast<uint32_t>((value >> 32) & 0xFFFF) << 5) | r);
    if (value > 0xFFFFFFFFFFFF) 
        codes.push_back(0xf2800000 | (3 << 21) | (static_cast<uint32_t>((value >> 48) & 0xFFFF) << 5) | r);
    return codes;
}

store_sp::store_sp(Reg t, int idx, RegType type = RegType::bit64)
:rt(t),index(idx),type(type)
{}

std::vector<std::uint32_t> store_sp::code_aarch()
{
    uint32_t imm12 = static_cast<uint32_t>(index) & 0xFFF;
    // 0xf90003e0 は STR Xt, [SP, #imm]
    return { (type == RegType::bit64 ? 0xf90003e0u : 0xb90003e0u) | (imm12 << 10) | (static_cast<uint8_t>(rt) & 0x1F) };
}

load_sp::load_sp(Reg t, int idx, RegType type = RegType::bit64)
:rt(t),index(idx),type(type)
{}

std::vector<std::uint32_t> load_sp::code_aarch()
{
    uint32_t imm12 = static_cast<uint32_t>(index) & 0xFFF;
    // 0xf94003e0 は LDR Xt, [SP, #imm]
    return { (type == RegType::bit64 ? 0xf94003e0u : 0xb94003e0u) | (imm12 << 10) | (static_cast<uint8_t>(rt) & 0x1F) };
}

b_cond::b_cond(Cond c, std::int32_t o)
:cond(c),offset(o)
{}

std::vector<std::uint32_t> b_cond::code_aarch()
{
    return { 0x54000000u | ((offset & 0x7FFFF) << 5) | (static_cast<uint8_t>(cond) & 0xF) };
}

bl_imm::bl_imm(std::int32_t o)
:offset(o)
{}

std::vector<std::uint32_t> bl_imm::code_aarch()
{
    // 0x94000000 は BL (Branch with Link)
    return { 0x94000000u | (offset & 0x03FFFFFF) };
}