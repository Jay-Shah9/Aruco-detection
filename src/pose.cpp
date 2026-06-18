#include <opencv2/opencv.hpp>
#include <opencv2/aruco.hpp>
#include <iostream>
#include <cmath>

// Convert radians to degrees
double toDeg(double rad) {
    return rad * 180.0 / CV_PI;
}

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
                cv::solvePnP(objPoints, corners[i], cameraMatrix, distCoeffs, rvec, tvec);

                // Draw 3D axis
                cv::drawFrameAxes(frame, cameraMatrix, distCoeffs, rvec, tvec, markerLength * 0.5f);

                // Convert rotation vector to rotation matrix
                cv::Mat rotMatrix;
                cv::Rodrigues(rvec, rotMatrix);

                // Extract Euler angles (roll, pitch, yaw) from rotation matrix
                double roll  = toDeg(atan2(rotMatrix.at<double>(2, 1), rotMatrix.at<double>(2, 2)));
                double pitch = toDeg(atan2(-rotMatrix.at<double>(2, 0),
                               sqrt(pow(rotMatrix.at<double>(2, 1), 2) +
                                    pow(rotMatrix.at<double>(2, 2), 2))));
                double yaw   = toDeg(atan2(rotMatrix.at<double>(1, 0), rotMatrix.at<double>(0, 0)));

                // Distance
                double distance = cv::norm(tvec);

                // Get center for text placement
                cv::Point2f center(0, 0);
                for (auto& corner : corners[i]) center += corner;
                center /= 4.0f;

                // Display on screen
                std::string line1 = "ID:" + std::to_string(ids[i]) +
                                    " D:" + std::to_string(distance).substr(0, 4) + "m";
                std::string line2 = "R:" + std::to_string((int)roll) +
                                    " P:" + std::to_string((int)pitch) +
                                    " Y:" + std::to_string((int)yaw);

                cv::putText(frame, line1, cv::Point(center.x - 60, center.y - 30),
                            cv::FONT_HERSHEY_SIMPLEX, 0.5, cv::Scalar(0, 255, 255), 2);
                cv::putText(frame, line2, cv::Point(center.x - 60, center.y - 10),
                            cv::FONT_HERSHEY_SIMPLEX, 0.5, cv::Scalar(255, 255, 0), 2);

                // Print to console
                std::cout << "Marker " << ids[i]
                          << " | Pos X:" << tvec[0]
                          << " Y:" << tvec[1]
                          << " Z:" << tvec[2]
                          << " | Dist: " << distance << "m"
                          << " | Roll:" << (int)roll
                          << " Pitch:" << (int)pitch
                          << " Yaw:" << (int)yaw
                          << std::endl;
            }
        }

        cv::imshow("Pose Estimation", frame);
        if (cv::waitKey(1) == 27) break;
    }

    return 0;
}