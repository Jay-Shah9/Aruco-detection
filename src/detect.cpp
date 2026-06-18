#include <opencv2/opencv.hpp>
#include <opencv2/aruco.hpp>
#include <iostream>

int main() {
    cv::VideoCapture cap(0);
    if (!cap.isOpened()) {
        std::cerr << "Cannot open camera" << std::endl;
        return -1;
    }

    cv::aruco::Dictionary dictionary = cv::aruco::getPredefinedDictionary(cv::aruco::DICT_6X6_250);
    cv::aruco::DetectorParameters params;
    cv::aruco::ArucoDetector detector(dictionary, params);

    std::cout << "Point camera at markers. ESC to quit." << std::endl;

    cv::Mat frame;
    while (true) {
        cap >> frame;
        if (frame.empty()) break;

        std::vector<int> ids;
        std::vector<std::vector<cv::Point2f>> corners;
        std::vector<std::vector<cv::Point2f>> rejected;

        detector.detectMarkers(frame, corners, ids, rejected);

        if (!ids.empty()) {
            cv::aruco::drawDetectedMarkers(frame, corners, ids);

            for (size_t i = 0; i < ids.size(); i++) {
                cv::Point2f center(0, 0);
                for (auto& corner : corners[i]) {
                    center += corner;
                }
                center /= 4.0f;

                std::cout << "Marker " << ids[i]
                          << " at (" << center.x << ", " << center.y << ")"
                          << std::endl;
            }
        }

        cv::imshow("ArUco Detection", frame);
        if (cv::waitKey(1) == 27) break;
    }

    return 0;
}