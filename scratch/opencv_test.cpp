#include <opencv2/opencv.hpp>
#include <iostream>

int main()
{
    cv::Mat img(224,224,CV_8UC3);

    std::cout
        << img.cols
        << " "
        << img.rows
        << std::endl;

    return 0;
}
