#include <NvInfer.h>
#include <fstream>
#include <iostream>

int main()
{
    std::ifstream file(
        "/home/jetson/multiple_3d/models/hand_landmark.engine",
        std::ios::binary);

    if(!file)
    {
        std::cout << "engine open failed\n";
        return 1;
    }

    std::cout
        << "engine file ok"
        << std::endl;

    return 0;
}
