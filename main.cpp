#include <iostream>
#include <filesystem>
#include <unordered_set>

int main(int argc, char* argv[]) {

    if(argc < 2){
        std::cerr << "Usage: " << argv[0] << " <directory_path>" << std::endl;
        return 1;
    }

    std::unordered_set<std::string> images = {".jpg",".png", ".bmp"};
    size_t txtCount = 0, imgCount = 0, exeCount = 0, otherCount = 0;
    uintmax_t txtSize = 0, imgSize = 0, exeSize = 0, otherSize = 0;

    for(const auto& entry : std::filesystem::recursive_directory_iterator(argv[1])) {
        if(!entry.is_regular_file()) {
            continue;
        }
        auto ext = entry.path().extension().string();
        auto size = entry.file_size();

        if(ext == ".txt") {
            txtCount++;
            txtSize += size;
        } else if(images.count(ext)) {
            imgCount++;
            imgSize += size;
        } else if(ext == ".exe") {
            exeCount++;
            exeSize += size;
        } else {
            otherCount++;
            otherSize += size;
        }
    }

    std::cout << "Text Files: " << txtCount << " size, " << txtSize << " bytes" << std::endl;
    std::cout << "Image Files: " << imgCount << " size, " << imgSize << " bytes" << std::endl;
    std::cout << "Executable Files: " << exeCount << " size, " << exeSize << " bytes" << std::endl;
    std::cout << "Other Files: " << otherCount << " size, " << otherSize << " bytes" << std::endl;

    return 0;
}