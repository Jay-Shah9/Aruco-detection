#include <opencv2/opencv.hpp>
#include <opencv2/aruco.hpp>
#include <opencv2/aruco/charuco.hpp>
#include <iostream>
#include <vector>

int main() {
    cv::aruco::Dictionary dictionary = cv::aruco::getPredefinedDictionary(cv::aruco::DICT_6X6_250);
    cv::aruco::CharucoBoard board(cv::Size(5, 7), 0.04f, 0.02f, dictionary);
    cv::aruco::CharucoDetector detector(board);

    cv::VideoCapture cap(0);
    if (!cap.isOpened()) {
        std::cerr << "Cannot open camera" << std::endl;
        return -1;
    }

    std::vector<std::vector<cv::Point2f>> allCorners;
    std::vector<std::vector<int>> allIds;
    cv::Size imageSize;

    std::cout << "Hold the printed ChArUco board in front of the camera." << std::endl;
    std::cout << "Press 'c' to capture (aim for 15-20 from different angles)" << std::endl;
    std::cout << "Press 'q' when done" << std::endl;

    cv::Mat frame;
    int captureCount = 0;

    while (true) {
        cap >> frame;
        if (frame.empty()) break;
        imageSize = frame.size();

        cv::Mat display = frame.clone();

        std::vector<cv::Point2f> charucoCorners;
        std::vector<int> charucoIds;
        std::vector<std::vector<cv::Point2f>> markerCorners;
        std::vector<int> markerIds;

        detector.detectBoard(frame, charucoCorners, charucoIds, markerCorners, markerIds);

        if (!charucoIds.empty()) {
            cv::aruco::drawDetectedCornersCharuco(display, charucoCorners, charucoIds);

            std::string text = "Corners: " + std::to_string(charucoIds.size()) +
                               " | Captures: " + std::to_string(captureCount);
            cv::putText(display, text, cv::Point(10, 30),
                        cv::FONT_HERSHEY_SIMPLEX, 0.7, cv::Scalar(0, 255, 0), 2);
        }

        cv::imshow("Calibration", display);
        int key = cv::waitKey(30);

        if (key == 'c' && charucoIds.size() > 4) {
            allCorners.push_back(charucoCorners);
            allIds.push_back(charucoIds);
            captureCount++;
            std::cout << "Captured frame " << captureCount
                      << " (" << charucoIds.size() << " corners)" << std::endl;
        }

        if (key == 'q') break;
    }

    cv::destroyAllWindows();

    if (captureCount < 5) {
        std::cerr << "Need at least 5 captures. Got " << captureCount << std::endl;
        return -1;
    }

    std::cout << "Calibrating with " << captureCount << " frames..." << std::endl;

    // Build matching object points for each frame
    std::vector<cv::Point3f> boardObjPoints;
    std::vector<std::vector<cv::Point3f>> allObjPoints;

    // Get all charuco corner positions on the board
    board.matchImagePoints(allCorners[0], allIds[0], boardObjPoints, allCorners[0]);
    // That was just to check it works, now do it properly for each frame

    allObjPoints.clear();
    std::vector<std::vector<cv::Point2f>> filteredCorners;

    for (size_t i = 0; i < allCorners.size(); i++) {
        std::vector<cv::Point3f> objPts;
        std::vector<cv::Point2f> imgPts;

        board.matchImagePoints(allCorners[i], allIds[i], objPts, imgPts);

        if (objPts.size() > 4) {
            allObjPoints.push_back(objPts);
            filteredCorners.push_back(imgPts);
        }
    }

    cv::Mat cameraMatrix, distCoeffs;
    std::vector<cv::Mat> rvecs, tvecs;

    double repError = cv::calibrateCamera(
        allObjPoints,
        filteredCorners,
        imageSize,
        cameraMatrix,
        distCoeffs,
        rvecs,
        tvecs
    );

    std::cout << "Reprojection error: " << repError << std::endl;

    if (repError > 1.0) {
        std::cout << "Warning: error is high. Try recalibrating with better captures." << std::endl;
    } else {
        std::cout << "Calibration looks good!" << std::endl;
    }

    cv::FileStorage fs("calibration.yml", cv::FileStorage::WRITE);
    fs << "camera_matrix" << cameraMatrix;
    fs << "dist_coeffs" << distCoeffs;
    fs << "reprojection_error" << repError;
    fs.release();

    std::cout << "Saved to calibration.yml" << std::endl;
    return 0;
}