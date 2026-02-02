#include "camera.h"
#include <iostream>

CameraCapture::CameraCapture(int camIndex)
    : camIndex_(camIndex), running_(false) {}

bool CameraCapture::start() {
    if (running_) return false;

    if (!cap_.open(camIndex_)) {
        std::cerr << "Failed to open camera " << camIndex_ << std::endl;
        return false;
    }

    running_ = true;
    th_ = std::thread(&CameraCapture::captureLoop, this);
    return true;
}

void CameraCapture::stop() {
    if (!running_) return;
    running_ = false;
    if (th_.joinable()) th_.join();
    cap_.release();
}

CameraCapture::~CameraCapture() {
    stop();
}

bool CameraCapture::getLatestFrame(cv::Mat &out) {
    std::lock_guard<std::mutex> lock(mtx_);
    if (frame_.empty()) return false;
    frame_.copyTo(out);
    return true;
}

bool CameraCapture::waitForFrame(cv::Mat &out) {
    std::unique_lock<std::mutex> lock(mtx_);
    cv_.wait(lock, [this]{ return !running_ || !frame_.empty(); });
    if (!running_ && frame_.empty()) return false;
    frame_.copyTo(out);
    return true;
}

void CameraCapture::captureLoop() {
    cv::Mat tmp;
    while (running_) {
        if (!cap_.read(tmp)) {
            std::cerr << "Camera " << camIndex_ << " read failed\n";
            break;
        }

        {
            std::lock_guard<std::mutex> lock(mtx_);
            tmp.copyTo(frame_);
        }
        cv_.notify_all();
    }
    running_ = false;
}
