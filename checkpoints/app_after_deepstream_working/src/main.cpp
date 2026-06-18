#include <iostream>

#include "Pipeline.hpp"

int main()
{
    Pipeline pipeline;

    if(!pipeline.initialize())
    {
        std::cerr
            << "Pipeline initialization failed\n";

        return -1;
    }

    return pipeline.run() ? 0 : -1;
}
