#include <iostream>
#include <string>
#include <cstring>
#include "SG_StereoDepth_api.h"

void print_usage(const char *prog_name) {
    std::cout << "Usage:\n";
    std::cout << prog_name << " -mode <0|1|2> [-left <path>] [-right <path>] [-width <width>] [-height <height>] [-key <path>]\n\n";

    std::cout << "Required:\n";
    std::cout << "  -mode:\n"; 
    std::cout << "    0 : Picture infer (need -left -right image path)\n"; 
    std::cout << "    1 : YUV video infer (need -left -right device path)\n"; 
    std::cout << "    2 : RAW video infer (need -left -right device path)\n\n";
    std::cout << "  -width  input image width (e.g. 1920)\n";
    std::cout << "  -height input image height (e.g. 1536)\n";
    std::cout << "  -enc    encrypted model path (.enc)\n";
    std::cout << "  -lic    license file path (.license)\n";
    std::cout << "  -key    public key file path (.pem)\n";

    std::cout << "Optional:\n";
    std::cout << "  -json   calibration json path\n\n";

    std::cout << "Examples:\n";
    std::cout << prog_name << " -mode 0 -left left.jpg -right right.jpg -width 1920 -height 1536 -enc xxx.enc -lic xxx.license -key xxx.pem\n";
    std::cout << prog_name << " -mode 1 -left /dev/video2 -right /dev/video3 -width 1920 -height 1536 -enc xxx.enc -lic xxx.license -key xxx.pem\n";
}

int main(int argc, char* argv[]) {
    if (argc < 14) {
        print_usage(argv[0]);
        return -1;
    }

    int mode = -1;
    std::string left_path;
    std::string right_path;

    int width = 0;
    int height = 0;

    std::string enc_path;
    std::string lic_path;
    std::string key_path;
    std::string json_path;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-mode") == 0 && i + 1 < argc) {
            mode = std::stoi(argv[++i]);
            sDepth::mode_ = mode;
        }
        else if (strcmp(argv[i], "-left") == 0 && i + 1 < argc) {
            left_path = argv[++i];
            sDepth::left_img_path = left_path;
        }
        else if (strcmp(argv[i], "-right") == 0 && i + 1 < argc) {
            right_path = argv[++i];
            sDepth::right_img_path = right_path;
        }
        else if (strcmp(argv[i], "-width") == 0 && i + 1 < argc) {
            width = std::stoi(argv[++i]);
            sDepth::width_ = width;
        }
        else if (strcmp(argv[i], "-height") == 0 && i + 1 < argc) {
            height = std::stoi(argv[++i]);
            sDepth::height_ = height;
        }
        else if (strcmp(argv[i], "-enc") == 0 && i + 1 < argc) {
            enc_path = argv[++i];
            sDepth::encrypted_file = enc_path;
        }
        else if (strcmp(argv[i], "-lic") == 0 && i + 1 < argc) {
            lic_path = argv[++i];
            sDepth::license_path = lic_path;
        }
        else if (strcmp(argv[i], "-key") == 0 && i + 1 < argc) {
            key_path = argv[++i];
            sDepth::pubkey_path = key_path;
        }
        else if (strcmp(argv[i], "-json") == 0 && i + 1 < argc) {
            json_path = argv[++i];
            sDepth::calib_file_path = json_path;
        }
        else {
            std::cerr << "Unknown or incomplete argument: " << argv[i] << std::endl;
            print_usage(argv[0]);
            return -1;
        }
    }

    if (mode < 0 || mode > 2) {
        std::cerr << "Error: invalid mode (0~2)\n";
        return -1;
    }

    if (left_path.empty() || right_path.empty()) {
        std::cerr << "Error: missing -left or -right\n";
        return -1;
    }

    if (mode == 1 && (width <= 0 || height <= 0)) {
        std::cerr << "Error: video mode missing resolution, using default\n";
        return -1;
    }

    if (key_path.empty()) {
        std::cerr << "Error: missing -key\n";
        return -1;
    }

    bool ret = sDepth::SG_STEREO_INIT();

    if (!ret) {
        std::cerr << "SG_STEREO_INIT failed\n";
        return -1;
    }

    ret = sDepth::SG_STEREO_PROCESS();

    if (!ret) {
        std::cerr << "SG_STEREO_PROCESS failed" << std::endl;
    }

    if (mode == 0) {
        std::_Exit(0);
    }

    sDepth::SG_STEREO_DEINIT();
    return 0;
}