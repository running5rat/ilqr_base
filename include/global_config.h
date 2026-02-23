#pragma once
#ifndef __GLOBAL_CONFIG_HPP
#define __GLOBAL_CONFIG_HPP

#include <any>
#include <unordered_map>
#include <vector>

class GlobalConfig {
  private:
    static GlobalConfig* instance;
    std::unordered_map<std::string, std::any> config_map;

    GlobalConfig() {}

    GlobalConfig(const GlobalConfig&) = delete;
    GlobalConfig& operator=(const GlobalConfig&) = delete;

    void load_file(const std::string& filePath);

  public:
    static GlobalConfig* get_instance(const std::string& filePath = "");
    bool has_key(std::string key_str);

    template <typename T>
    T get_config(const std::string& key) const;

    static void destroy_instance();
};

#endif
