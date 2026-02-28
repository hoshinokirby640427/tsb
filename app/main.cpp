#include "pch.hpp"
#include "gen.hpp"
#include "mlang.hpp"


void generate_fibonacci() {
    std::vector<std::shared_ptr<mlang>> mvec;
    Generator gen;

    // ラベルオブジェクトの作成
    auto lbl_fib_start = std::make_shared<Label>();
    auto lbl_base_case = std::make_shared<Label>();
    auto lbl_recursive_step = std::make_shared<Label>();

    // --- [Function: fib] ---
    mvec.push_back(lbl_fib_start); // fib関数の開始地点
    mvec.push_back(std::make_shared<prologue>());

    // n < 2 の判定
    mvec.push_back(std::make_shared<mov_64>(Reg::R1, 2));
    mvec.push_back(std::make_shared<cmp_reg>(Reg::R0, Reg::R1));
    
    // n < 2 なら BaseCase へジャンプ
    mvec.push_back(std::make_shared<b_label>(Cond::LessThan, lbl_base_case));

    // --- Recursive Step ---
    mvec.push_back(lbl_recursive_step);
    mvec.push_back(std::make_shared<store_sp>(Reg::R0, 2)); // [SP, #0] = n

    // fib(n-1) 呼び出し
    mvec.push_back(std::make_shared<mov_64>(Reg::R1, 1));
    mvec.push_back(std::make_shared<binary_op>(Op::SUB, Reg::R0, Reg::R0, Reg::R1));
    mvec.push_back(std::make_shared<bl_label>(lbl_fib_start)); // 再帰呼び出し

    // fib(n-1) の結果を退避し、元の n を復元
    mvec.push_back(std::make_shared<store_sp>(Reg::R0, 3)); // [SP, #8] = fib(n-1)
    mvec.push_back(std::make_shared<load_sp>(Reg::R0, 2));  // R0 = n

    // fib(n-2) 呼び出し
    mvec.push_back(std::make_shared<mov_64>(Reg::R1, 2));
    mvec.push_back(std::make_shared<binary_op>(Op::SUB, Reg::R0, Reg::R0, Reg::R1));
    mvec.push_back(std::make_shared<bl_label>(lbl_fib_start)); // 再帰呼び出し

    // 加算: R0 (fib(n-2)の結果) + [SP, #8] (fib(n-1)の結果)
    mvec.push_back(std::make_shared<load_sp>(Reg::R1, 3));
    mvec.push_back(std::make_shared<binary_op>(Op::ADD, Reg::R0, Reg::R0, Reg::R1));

    // 終了処理
    mvec.push_back(std::make_shared<epilogue>());
    mvec.push_back(std::make_shared<ret_to_lr>());

    // --- Base Case ---
    mvec.push_back(lbl_base_case);
    mvec.push_back(std::make_shared<epilogue>());
    mvec.push_back(std::make_shared<ret_to_lr>());

    // --- [Main / Entry Point] ---
    auto lbl_main = std::make_shared<Label>();
    mvec.push_back(lbl_main);

    mvec.push_back(std::make_shared<align_sp>());

    mvec.push_back(std::make_shared<mov_64>(Reg::R0, 10)); // fib(10)
    mvec.push_back(std::make_shared<bl_label>(lbl_fib_start));
    
    // システムコール exit
    mvec.push_back(std::make_shared<mov_64>(Reg::R8, 93));
    mvec.push_back(std::make_shared<svc_call>());

    // --- バイナリ生成 ---
    gen.generate_code(mvec,lbl_main);
    gen.generate_exe("field/debug");
}


int main()
{
#ifdef DEBUG_MODE
    generate_fibonacci();
#else
    return 0;
#endif
}