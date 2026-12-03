// Include a bunch of common headers
#include <fstream>
#include <string>
#include <iostream>
#include <unordered_map>
#include <vector>
#include <functional>

// Read a file line by line with a callback for each line. Prevent the main files from having this code everytime
inline bool ReadFile(const char* file, std::function<void(const std::string&)> lineCallback){
    std::ifstream stream(file);
    if(!stream){
        return false;
    }
    std::string line;
    while(std::getline(stream, line)) lineCallback(line);
    stream.close();
    return true;
}

inline std::string GetFileContent(const char* file){
     std::ifstream stream(file);
    if(!stream) throw std::runtime_error("Failed to open file.");

    stream.seekg(0, std::ios::end);
    std::streampos size = stream.tellg();
    if(size < 0) throw std::runtime_error("File size is invalid: " + std::to_string(size));

    std::string contents;
    contents.resize(size);
    stream.seekg(0, std::ios::beg);
    stream.read(&contents[0], size);
    if(!stream) throw std::runtime_error("Failed to read file.");

    stream.close();
    return contents;
}