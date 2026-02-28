#pragma once
#include "pch.hpp"
#include "mlang.hpp"

class Generator {
private:
    std::vector<uint8_t> code;

    void emit4(uint32_t bin) {
        code.push_back((bin >> 0) & 0xFF);
        code.push_back((bin >> 8) & 0xFF);
        code.push_back((bin >> 16) & 0xFF);
        code.push_back((bin >> 24) & 0xFF);
    }

public:
    uint64_t entry_point_addr = 0x401000; // デフォルト

    void generate_code(const std::vector<std::shared_ptr<mlang>>& vec, std::shared_ptr<Label> main_label) {
        code.clear();
        
        // --- パス 1: アドレスの確定 ---
        uint32_t current_pc = 0x401000; // ELFヘッダ(120byte)の直後
        for (auto& i : vec) {
            if (auto lbl = std::dynamic_pointer_cast<Label>(i)) {
                lbl->address = current_pc;
            }
            current_pc += i->code_aarch().size() * 4;
        }

        // mainラベルのアドレスをエントリポイントとして記録
        if (main_label) {
            entry_point_addr = main_label->address;
        }

        // --- パス 2: 命令の生成 ---
        current_pc = 0x401000;
        for (auto& i : vec) {
            if (auto jump = std::dynamic_pointer_cast<JumpInstruction>(i)) {
                jump->set_pc(current_pc);
            }

            auto codes = i->code_aarch();
            for (uint32_t t : codes) {
                emit4(t);
                current_pc += 4;
            }
        }
    }

    void generate_exe(const std::string& filename) {
    std::ofstream f(filename, std::ios::binary);
    
    // ヘッダを 4096 バイト (1ページ分) 用意する
    std::vector<uint8_t> header(4096, 0);

    // ELFヘッダの基本データ
    uint8_t base_header[120] = {
        0x7f, 'E', 'L', 'F', 2, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 
        2, 0, 0xb7, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, // 0x18: Entry Point
        0x40, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 64, 0, 56, 0, 1, 0, 0, 0, 0, 0, 0, 0,
        1, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0x40, 0, 0, 0, 0, 0, 0, 0, 0x40, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0  // 0x60: File/Mem Size
    };
    std::copy(base_header, base_header + 120, header.begin());

    // 1. エントリポイントの修正 (コード開始を 0x401000 にする)
    // generate_code 内の current_pc 初期値を 0x401000 に書き換えてください
    for(int i=0; i<8; ++i) {
        header[0x18 + i] = (entry_point_addr >> (i * 8)) & 0xFF;
    }

    // 2. サイズ計算 (ヘッダ 4096 + コード)
    uint64_t full_size = 4096 + code.size();
    for(int i=0; i<8; ++i) {
        header[0x60 + i] = (full_size >> (i * 8)) & 0xFF;
        header[0x68 + i] = (full_size >> (i * 8)) & 0xFF;
    }

    f.write((char*)header.data(), header.size());
    f.write((char*)code.data(), code.size());
    f.close();
    chmod(filename.c_str(), 0755);
}

};
