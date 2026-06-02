#pragma once
#include <string>
#include <opencv2/opencv.hpp>

namespace sDepth {

enum SGMode {
    MODE_PICTURE_INFER = 0,
    MODE_YUV_VIDEO_INFER = 1,
    MODE_RAW_VIDEO_INFER = 2
};

extern int mode_;
extern int width_;
extern int height_;
extern std::string left_img_path;
extern std::string right_img_path;
extern std::string calib_file_path;
extern std::string encrypted_file;
extern std::string license_path;
extern std::string pubkey_path;

/**
 * @brief Initialize stereo depth SDK
 *
 * This function initializes the stereo depth pipeline, loads configuration,
 * and prepares image preprocessing and inference backend.
 *
 * @return true if initialization succeeds
 * @return false if initialization fails (e.g. invalid paths or missing resources)
 */
bool SG_STEREO_INIT();

/**
 * @brief Run stereo depth inference for a single frame
 *
 * Processes input stereo images, performs rectification and depth estimation,
 * and outputs the resulting disparity or depth map.
 *
 * @return true if inference succeeds
 * @return false if processing fails or SDK is not initialized
 */
bool SG_STEREO_PROCESS();

/**
 * @brief Release all SDK resources
 *
 * Frees memory, GPU buffers, threads, and other internal resources allocated
 * during initialization or inference.
 *
 * @return true if cleanup succeeds
 * @return false if cleanup fails
 */
bool SG_STEREO_DEINIT();

}