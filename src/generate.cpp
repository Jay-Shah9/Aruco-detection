#include <opencv2/opencv.hpp>
#include <opencv2/aruco.hpp>
#include <iostream>

int main() {
    cv::aruco::Dictionary dictionary = cv::aruco::getPredefinedDictionary(cv::aruco::DICT_6X6_250);

    int count;
    std::cout << "How many markers to generate? ";
    std::cin >> count;

    for (int id = 0; id < count; id++) {
        cv::Mat markerImage;
        cv::aruco::generateImageMarker(dictionary, id, 400, markerImage, 1);

        cv::Mat bordered;
        cv::copyMakeBorder(markerImage, bordered, 30, 30, 30, 30,
                           cv::BORDER_CONSTANT, cv::Scalar(255));

        std::string filename = "marker_" + std::to_string(id) + ".png";
        cv::imwrite(filename, bordered);
        std::cout << "Saved " << filename << std::endl;
    }

    std::cout << "Done!" << std::endl;
    return 0;
}