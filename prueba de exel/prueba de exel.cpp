#include <iostream>
#include <filesystem>

#include <filesystem>
namespace fs = std::filesystem;

#include <string>

int main() {
    std::string base_folder;
    std::cout << "Enter the base folder path: ";
    std::getline(std::cin, base_folder);

    if (!fs::exists(base_folder)) {
        std::cerr << "ERROR: Folder does not exist -> " << base_folder << std::endl;
        return 1;
    }

    std::string excel_folder = base_folder + "/Excel";
    std::string other_folder = base_folder + "/Other";

    if (!fs::exists(excel_folder)) {
        fs::create_directory(excel_folder);
    }
    if (!fs::exists(other_folder)) {
        fs::create_directory(other_folder);
    }

    for (const auto& entry : fs::directory_iterator(base_folder)) {
        if (fs::is_regular_file(entry)) {
            std::string extension = entry.path().extension().string();

            try {
                std::string destination_folder = (extension == ".xls" || extension == ".xlsx") ? excel_folder : other_folder;
                fs::rename(entry.path(), destination_folder + "/" + entry.path().filename().string());
                std::cout << "Moved to " << (extension == ".xls" || extension == ".xlsx" ? "Excel" : "Other") << ": " << entry.path().filename().string() << std::endl;
            }
            catch (const std::exception& e) {
                std::cerr << "Failed to move " << entry.path().filename().string() << " -> " << e.what() << std::endl;
            }
        }
    }

    std::cout << "✅ Files organized successfully." << std::endl;
    return 0;
}

