#include "pch.hpp"
#include "gen.hpp"
#include "mlang.hpp"

int main()
{
#ifdef DEBUG_MODE
    std::vector<std::unique_ptr<mlang>> mvec;
    Generator g;
    mvec.push_back(std::make_unique<mov_to_w0>(10));
    mvec.push_back(std::make_unique<store_w0>(0));

    mvec.push_back(std::make_unique<load_w0>(0));
    mvec.push_back(std::make_unique<mov_to_w1>(10));
    mvec.push_back(std::make_unique<cmp_w0_w1>());
    mvec.push_back(std::make_unique<b_ne>(3));

    mvec.push_back(std::make_unique<mov_to_w0>(100));
    mvec.push_back(std::make_unique<b_label>(2));
    mvec.push_back(std::make_unique<mov_to_w0>(1));



    g.generate_code(mvec);
    g.generate_exe("field/debug");
#else
    return 0;
#endif
}