#include <opencv2/opencv.hpp>
#include <opencv2/aruco.hpp>
#include <iostream>
#include <cmath>

int main() {
    // Load calibration
    cv::Mat cameraMatrix, distCoeffs;
    cv::FileStorage fs("calibration.yml", cv::FileStorage::READ);
    if (!fs.isOpened()) {
        std::cerr << "calibration.yml not found! Run calibration first." << std::endl;
        return -1;
    }
    fs["camera_matrix"] >> cameraMatrix;
    fs["dist_coeffs"] >> distCoeffs;
    fs.release();

    std::cout << "Calibration loaded." << std::endl;

    cv::VideoCapture cap(0);
    if (!cap.isOpened()) {
        std::cerr << "Cannot open camera" << std::endl;
        return -1;
    }

    cv::aruco::Dictionary dictionary = cv::aruco::getPredefinedDictionary(cv::aruco::DICT_6X6_250);
    cv::aruco::DetectorParameters detParams;
    cv::aruco::ArucoDetector detector(dictionary, detParams);

    // Marker side length in meters — MEASURE YOUR PRINTED MARKER
    float markerLength = 0.05f; // 5 cm

    // Define the 3D points of the marker corners
    std::vector<cv::Point3f> objPoints = {
        {-markerLength / 2,  markerLength / 2, 0},
        { markerLength / 2,  markerLength / 2, 0},
        { markerLength / 2, -markerLength / 2, 0},
        {-markerLength / 2, -markerLength / 2, 0}
    };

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
                cv::Vec3d rvec, tvec;

                // Solve for pose
                cv::solvePnP(objPoints, corners[i], cameraMatrix, distCoeffs, rvec, tvec);

                // Draw 3D axis on the marker
                cv::drawFrameAxes(frame, cameraMatrix, distCoeffs, rvec, tvec, markerLength * 0.5f);

                // Calculate distance
                double distance = cv::norm(tvec);

                // Display info on screen
                cv::Point2f center(0, 0);
                for (auto& corner : corners[i]) center += corner;
                center /= 4.0f;

                std::string distText = "ID:" + std::to_string(ids[i]) +
                                       " D:" + std::to_string(distance).substr(0, 4) + "m";
                cv::putText(frame, distText, cv::Point(center.x - 40, center.y - 20),
                            cv::FONT_HERSHEY_SIMPLEX, 0.6, cv::Scalar(0, 255, 255), 2);

                std::cout << "Marker " << ids[i]
                          << " | X:" << tvec[0]
                          << " Y:" << tvec[1]
                          << " Z:" << tvec[2]
                          << " | Distance: " << distance << "m" << std::endl;
            }
        }

        cv::imshow("Pose Estimation", frame);
        if (cv::waitKey(1) == 27) break;
    }

    return 0;
}