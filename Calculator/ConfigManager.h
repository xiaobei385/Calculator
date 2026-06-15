#ifndef CONFIG_MANAGER_H
#define CONFIG_MANAGER_H

#include <string>
#include <map>

class ConfigManager {
private:
    std::string filename;
    std::map<std::string, std::string> configs;

public:
    ConfigManager(const std::string& fname = "config.txt");

    void load();
    void save();
    std::string get(const std::string& key, const std::string& defaultVal = "");
    void set(const std::string& key, const std::string& value);
};

#endif
