#pragma once

#include <string>
#include <vector>

namespace xpt {
namespace identity {

constexpr const char* kPluginSignature = "org.efbxp.plugin";
constexpr const char* kCommandPrefix = "efbxp";
constexpr const char* kDatarefPrefix = "efbxp";

struct CompatibilityPrefixes {
    std::vector<std::string> datarefs;
    std::vector<std::string> commands;
};

inline CompatibilityPrefixes compatibilityPrefixes(bool providesAviTabAdapter) {
    CompatibilityPrefixes prefixes{{"xptablet"}, {"XPTablet"}};
    if (providesAviTabAdapter) {
        prefixes.datarefs.push_back("avitab");
        prefixes.commands.push_back("AviTab");
    }
    return prefixes;
}

} // namespace identity
} // namespace xpt
