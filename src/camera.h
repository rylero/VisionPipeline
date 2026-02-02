#pragma once

#include <opencv2/opencv.hpp>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <atomic>

class CameraCapture {
public:
    explicit CameraCapture(int camIndex);

    bool start();
    void stop();
    ~CameraCapture();

    // Get a copy of the latest frame (non-blocking)
    bool getLatestFrame(cv::Mat &out);

    // Optionally blocking wait for a new frame
    bool waitForFrame(cv::Mat &out);

private:
    void captureLoop();

    int camIndex_;
    cv::VideoCapture cap_;
    std::thread th_;
    std::atomic<bool> running_;

    std::mutex mtx_;
    std::condition_variable cv_;
    cv::Mat frame_;
};
