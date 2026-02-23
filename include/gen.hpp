#pragma once
#include "pch.hpp"
#include "mlang.hpp"

class Generator
{
private:
    std::vector<uint8_t> code;

    void emit4(uint32_t bin) {
        code.push_back((bin >> 0) & 0xFF);
        code.push_back((bin >> 8) & 0xFF);
        code.push_back((bin >> 16) & 0xFF);
        code.push_back((bin >> 24) & 0xFF);
    }
protected:
public:
    void generate_code(const std::vector<std::unique_ptr<mlang>>& vec) {
        for(auto& i : vec) {
            emit4(i->code_aarch());
        }
        //exit with w0
        emit4(0xd2800ba8); // mov x8, #93
        emit4(0xd4000001); // svc #0
    }
    void generate_exe(const std::string& filename) {
        std::ofstream f(filename, std::ios::binary);
        uint8_t header[120] = {
            0x7f, 'E', 'L', 'F', 2, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 
            2, 0, 0xb7, 0, 1, 0, 0, 0, 0x78, 0, 0x40, 0, 0, 0, 0, 0,
            0x40, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
            0, 0, 0, 0, 64, 0, 56, 0, 1, 0, 0, 0, 0, 0, 0, 0,
            1, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
            0, 0, 0x40, 0, 0, 0, 0, 0, 0, 0, 0x40, 0, 0, 0, 0, 0,
            0xFF, 0, 0, 0, 0, 0, 0, 0, 0xFF, 0, 0, 0, 0, 0, 0, 0
        };
        f.write((char*)header, 120);
        f.write((char*)code.data(), code.size());
        f.close();
        chmod(filename.c_str(), 0755);
    }
};