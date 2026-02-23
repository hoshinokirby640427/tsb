#include "pch.hpp"
#include "gen.hpp"
#include "mlang.hpp"

int main()
{
#ifdef DEBUG_MODE
    std::vector<std::unique_ptr<mlang>> mvec;
    Generator g;
    mvec.push_back(std::make_unique<mov_to_w0>(1));
    for(int i = 0; i < 85*300; ++i)
    {
        mvec.push_back(std::make_unique<mov_to_w1>(3));
        mvec.push_back(std::make_unique<add>());
    }
    mvec.push_back(std::make_unique<mov_to_w1>(1));
    mvec.push_back(std::make_unique<sub>());

    g.generate_code(mvec);
    g.generate_exe("field/debug");
#else
    return 0;
#endif
}