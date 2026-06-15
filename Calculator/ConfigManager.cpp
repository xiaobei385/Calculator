#include "ConfigManager.h"
#include <fstream>

ConfigManager::ConfigManager(const std::string& fname) : filename(fname) {
    load();
}

void ConfigManager::load() {
    std::ifstream file(filename);
    if (!file.is_open()) return;

    std::string line;
    while (std::getline(file, line)) {
        size_t pos = line.find('=');
        if (pos != std::string::npos) {
            std::string key = line.substr(0, pos);
            std::string value = line.substr(pos + 1);
            configs[key] = value;
        }
    }
}

void ConfigManager::save() {
    std::ofstream file(filename);
    for (const auto& pair : configs) {
        file << pair.first << "=" << pair.second << "\n";
    }
}

std::string ConfigManager::get(const std::string& key, const std::string& defaultVal) {
    auto it = configs.find(key);
    return it != configs.end() ? it->second : defaultVal;
}

void ConfigManager::set(const std::string& key, const std::string& value) {
    configs[key] = value;
    save();
}