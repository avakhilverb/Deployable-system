#include <iostream>

#include "DeepStreamPipeline.hpp"

int main()
{
    DeepStreamPipeline pipeline;

    if(!pipeline.initialize())
    {
        std::cerr
            << "Initialization failed\n";

        return -1;
    }

    if(!pipeline.run())
    {
        std::cerr
            << "Run failed\n";

        return -1;
    }

    return 0;
}
