#include <opencv2/opencv.hpp>
#include <opencv2/aruco.hpp>
#include <opencv2/aruco/charuco.hpp>
#include <iostream>

int main() {
    cv::aruco::Dictionary dictionary = cv::aruco::getPredefinedDictionary(cv::aruco::DICT_6X6_250);

    // 5 columns x 7 rows, 0.04m square size, 0.02m marker size
    cv::aruco::CharucoBoard board(cv::Size(5, 7), 0.04f, 0.02f, dictionary);

    cv::Mat boardImage;
    board.generateImage(cv::Size(600, 800), boardImage, 10, 1);

    cv::imwrite("charuco_board.png", boardImage);
    cv::imshow("ChArUco Board", boardImage);

    std::cout << "Board saved as charuco_board.png" << std::endl;
    std::cout << "Print this on A4 paper. Press any key to close." << std::endl;
    cv::waitKey(0);

    return 0;
}