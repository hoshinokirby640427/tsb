#pragma once
#include "pch.hpp"

// AArch64の汎用レジスタ (0-30)。31番は文脈によりゼロレジスタ(ZR)またはスタックポインタ(SP)
enum class Reg : uint8_t
{
    R0 = 0,
    R1,
    R2,
    R3,
    R4,
    R5,
    R6,
    R7,
    R8,
    R9,
    R10,
    R11,
    R12,
    R13,
    R14,
    R15,
    R16,
    R17,
    R18,
    R19,
    R20,
    R21,
    R22,
    R23,
    R24,
    R25,
    R26,
    R27,
    R28,
    R29,
    R30,
    ZR = 31,
    SP = 31
};

// 32bit(bit32)か64bit(bit64)かを指定。命令の第31ビット(sf)に影響
enum class RegType
{
    bit32,
    bit64,
};

// 条件付き分岐の条件コード。命令の第0-3ビットに格納される
enum class Cond : uint8_t
{
    Eq = 0x0,
    Neq = 0x1,
    GreaterEq = 0xa,
    LessThan = 0xb,
    GreaterThan = 0xc,
    LessEq = 0xd,
};

// 二項演算のベースオペコード。各命令のビット配置の基本となる値
enum class Op : uint32_t {
    ADD = 0x0b000000, // 加算
    SUB = 0x4b000000, // 減算
    AND = 0x0a000000, // 論理積
    OR = 0x2a000000, // 論理和
    XOR = 0x4a000000  // 排他的論理和
};

class mlang
{
private:
protected:
public:
    mlang() {};
    virtual ~mlang() = default;
    // 1つの論理的な命令から複数の機械語(32bit単位)を生成可能にする
    virtual std::vector<std::uint32_t> code_aarch()=0;
};

// --- 二項演算 (ADD, SUB, AND, OR, XOR) ---

class binary_op : public mlang
{
private:
    Op op;          // 基本となる命令の種類 (ADD, SUBなど)
    Reg rd;         // 宛先レジスタ (ビット0-4: Rd)
    Reg rn;         // 第1ソースレジスタ (ビット5-9: Rn)
    Reg rm;         // 第2ソースレジスタ (ビット16-20: Rm)
    RegType type;   // 32bitか64bitか (第31ビット: sf)
protected:
public:
    binary_op(Op,Reg,Reg,Reg,RegType);
    binary_op(Op o,Reg rd, Reg rn, Reg rm):binary_op(o,rd,rn,rm,RegType::bit64){}
    std::vector<std::uint32_t> code_aarch() override;
};

// --- 比較命令 (SUBSレジスタ版のエイリアス) ---

class cmp_reg : public mlang {
private:
    Reg rn;      // 比較対象1 (ビット5-9: Rn)
    Reg rm;      // 比較対象2 (ビット16-20: Rm)
    RegType type;// 32bitか64bitか (第31ビット: sf)
protected:
public:
    cmp_reg(Reg, Reg, RegType);
    cmp_reg(Reg rn, Reg rm):cmp_reg(rn,rm,RegType::bit64){}
    std::vector<std::uint32_t> code_aarch() override;
};

// --- 64bit即値ロード (MOVZ + MOVKs の複合) ---

class mov_64 : public mlang
{
private:
    Reg rd;                 // 値を格納するレジスタ (Rd)
    std::uint64_t value;    // ロードしたい64bitの数値
protected:
public:
    mov_64(Reg,std::uint64_t);
    std::vector<std::uint32_t> code_aarch() override;
};

// --- メモリ操作 (SP相対, LDR/STR) ---

class store_sp : public mlang
{
private:
    Reg rt;         // メモリへ書き込む値が入っているレジスタ (Rt)
    int index;      // SPからのオフセットインデックス (imm12: 64bitならindex*8バイト)
    RegType type;   // 32bitか64bitか
protected:
public:
    store_sp(Reg, int, RegType);
    store_sp(Reg r, int idx):store_sp(r,idx,RegType::bit64){}
    std::vector<std::uint32_t> code_aarch() override;
};

class load_sp : public mlang
{
private:
    Reg rt;      // メモリから値を読み込む先のレジスタ (Rt)
    int index;   // SPからのオフセットインデックス (imm12)
    RegType type;// 32bitか64bitか
protected:
public:
    load_sp(Reg, int, RegType);
    load_sp(Reg r, int idx):load_sp(r,idx,RegType::bit64){}
    std::vector<std::uint32_t> code_aarch() override;
};

// --- ジャンプ・制御流 ---

class b_cond : public mlang
{
private:
    Cond cond;   // 分岐条件 (EQ, NEなど, ビット0-3)
    std::int32_t offset; // 現在地からの相対命令数 (ビット5-23: imm19)
protected:
public:
    b_cond(Cond, std::int32_t);
    std::vector<std::uint32_t> code_aarch() override;
};

class bl_imm : public mlang
{
private:
    std::int32_t offset;    // 関数への相対命令数 (ビット0-25: imm26)
protected:
public:
    bl_imm(std::int32_t);
    std::vector<std::uint32_t> code_aarch() override;

};

class ret_to_lr : public mlang {
private:
protected:
public:
    // LRレジスタ(X30)に格納されたアドレスに復帰する
    std::vector<uint32_t> code_aarch() override { return { 0xd65f03c0u }; }
};

// --- スタックフレーム管理 ---

class prologue : public mlang {
public:
    // FP(X29)とLR(X30)をスタックに保存し、SPを32バイト分引き下げる
    std::vector<uint32_t> code_aarch() override { return { 0xa9be7bfdu }; } // stp x29, x30, [sp, #-32]!
};

class epilogue : public mlang {
public:
    // 保存していたFPとLRを復元し、SPを戻す
    std::vector<uint32_t> code_aarch() override { return { 0xa8c27bfdu }; } // ldp x29, x30, [sp], #32
};

// --- 特殊命令 ---

class svc_call : public mlang {
public:
    // スーパバイザコール (システムコールを実行するためにCPU特権レベルを上げる)
    std::vector<uint32_t> code_aarch() override { return { 0xd4000001u }; }
};

// ジャンプ命令が共通して持つインターフェース
class JumpInstruction {
public:
    virtual void set_pc(uint32_t pc) = 0;
};

// --- ラベルとジャンプ命令 ---

class Label : public mlang {
public:
    uint32_t address = 0;
    // ラベル自体はバイナリを生成しない
    std::vector<uint32_t> code_aarch() override { return {}; }
};

class b_label : public mlang, public JumpInstruction {
    Cond cond;
    std::shared_ptr<Label> target;
    uint32_t my_pc = 0;
public:
    b_label(Cond c, std::shared_ptr<Label> t) : cond(c), target(t) {}
    void set_pc(uint32_t pc) override { my_pc = pc; }

    std::vector<uint32_t> code_aarch() override {
        int32_t offset = (static_cast<int32_t>(target->address) - static_cast<int32_t>(my_pc)) / 4;
        return { 0x54000000u | ((offset & 0x7FFFF) << 5) | (static_cast<uint8_t>(cond) & 0xF) };
    }
};

class bl_label : public mlang, public JumpInstruction {
    std::shared_ptr<Label> target;
    uint32_t my_pc = 0;
public:
    bl_label(std::shared_ptr<Label> t) : target(t) {}
    void set_pc(uint32_t pc) override { my_pc = pc; }

    std::vector<uint32_t> code_aarch() override {
        int32_t offset = (static_cast<int32_t>(target->address) - static_cast<int32_t>(my_pc)) / 4;
        return { 0x94000000u | (offset & 0x03FFFFFF) };
    }
};

class align_sp : public mlang {
public:
    std::vector<uint32_t> code_aarch() override {
        return {
            0x910003e1, // mov x1, sp
            0x927cec21, // and x1, x1, #0xfffffffffffffff0 (下位4bitクリア)
            0x9100003f  // mov sp, x1
        };
    }
};


// class mov_to_w0 : public mlang
// {
// // w0 = imm
// private:
//     std::uint16_t imm;
// protected:
// public:
//     mov_to_w0(std::uint16_t b):imm(b){};
//     std::uint32_t code_aarch(){return (0x52800000 | (imm << 5));};
// };

// class mov_to_w1 : public mlang
// {
// // w1 = imm
// private:
//     std::uint16_t imm;
// protected:
// public:
//     mov_to_w1(std::uint16_t b):imm(b){};
//     std::uint32_t code_aarch(){return (0x52800000 | (imm << 5) | 1);};
// };

// class add : public mlang
// {
// // w0 = w0 + w1
// private:
// protected:
// public:
//     add(){};
//     std::uint32_t code_aarch(){return 0x0b010000;};
// };

// class sub : public mlang
// {
// // w0 = w0 - w1
// private:
// protected:
// public:
//     sub(){};
//     std::uint32_t code_aarch(){return 0x4b010000;};
// };

// class mul : public mlang
// {
// // w0 = w0 * w1
// private:
// protected:
// public:
//     mul(){};
//     std::uint32_t code_aarch(){return 0x1b017c00;}
// };

// class store_w0 : public mlang
// {
// // str w0, [sp, #index*4]
// private:
//     int offset;
// protected:
// public:
//     store_w0(int index):offset(index*4){};
//     std::uint32_t code_aarch(){return (0xb90003e0 | (((offset >> 2) & 0xFFF) << 10));};
// };

// class load_w0 : public mlang
// {
// // ldr w0, [sp, #index*4]
// private:
//     int offset;
// protected:
// public:
//     load_w0(int index):offset(index*4){};
//     std::uint32_t code_aarch(){return (0xb94003e0 | (((offset >> 2) & 0xFFF) << 10));};
// };

// class load_w1 : public mlang
// {
// // ldr w1, [sp, #index*4]
// private:
//     int offset;
// protected:
// public:
//     load_w1(int index):offset(index*4){};
//     std::uint32_t code_aarch(){return (0xb94003e1 | (((offset >> 2) & 0xFFF) << 10));};
// };

// class cmp_w0_w1 : public mlang
// {
// //  cmp w0  w1
// private:
// protected:
// public:
//     cmp_w0_w1(){};
//     std::uint32_t code_aarch(){return 0x6b01001f;};
// };

// class b_ne : public mlang 
// {
// // 条件付きジャンプ b.ne (Not Equal)
// // offsetは現在の命令からの相対位置（4バイト単位）
//     std::int32_t offset; // int32_tに広げる
// public:
//     b_ne(std::int32_t o): offset(o){};
//     std::uint32_t code_aarch() {
//         uint32_t imm19 = (static_cast<uint32_t>(offset) & 0x7FFFF);
//         return (0x54000000 | (imm19 << 5) | 1); // 末尾の1は .ne 条件コード
//     };

// };


// class b_label : public mlang
// {
// // 無条件ジャンプ: b
// // offsetは現在の命令からの相対位置（4バイト単位）
// private:
//     std::int32_t offset;
// protected:
// public:
//     b_label(std::int32_t o): offset(o){};
//     void update_offset(std::int32_t o){offset=o;};
//     std::uint32_t code_aarch()
//     {
//         uint32_t imm26 = (offset & 0x3FFFFFF);
//         return (0x14000000 | imm26);
//     };
// };

// class bl : public mlang
// {
// // bl <label_offset>: 戻り先をLRに保存してジャンプ
// // offsetは現在の命令からの相対位置（4バイト単位）
// private:
//     std::int32_t offset;
// protected:
// public:
//     bl(std::int32_t o):offset(o){};
//     void update_offset(std::int32_t o){offset=o;};
//     std::uint32_t code_aarch()
//     {
//         return 0x94000000 | (offset & 0x03FFFFFF);
//     };
// };

// class ret_to_lr : public mlang
// {
// // LRのアドレスに戻る
// private:
// protected:
// public:
//     ret_to_lr(){};
//     std::uint32_t code_aarch()
//     {
//         return 0xd65f03c0;
//     };
// };

// class prologue : public mlang
// {
// // プロローグ: スタックを確保し、LRを保存する
// // stp x29, x30, [sp, #-32]! (x30=LR, x29=FP)
// private:
// protected:
// public:
//     prologue(){};
//     std::uint32_t code_aarch()
//     {
//         return 0xa9be7bfd;
//     };
// };

// class epilogue : public mlang
// {
// // エピローグ: 保存したLRを復元し、スタックを解放する
// // ldp x29, x30, [sp], #32
// private:
// protected:
// public:
//     epilogue(){};
//     std::uint32_t code_aarch()
//     {
//         return 0xa8c27bfd;
//     };
// };

// class mov_x8_93 : public mlang
// {
// // mov x8 #93
// private:
// protected:
// public:
//     mov_x8_93(){};
//     std::uint32_t code_aarch()
//     {
//         return 0xd2800ba8;
//     };
// };

// class svc_0 : public mlang
// {
// //  svc #0
// private:
// protected:
// public:
//     svc_0(){};
//     std::uint32_t code_aarch()
//     {
//         return 0xd4000001;
//     };
// };