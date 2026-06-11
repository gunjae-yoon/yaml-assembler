#pragma once

#include <yaml-cpp/yaml.h>

#include <filesystem>
#include <span>

namespace yaml_assembler {

// Deep-merge overlay into base. Maps are merged recursively; sequences and
// scalars in overlay replace those in base.
YAML::Node Merge(const YAML::Node& base, const YAML::Node& overlay);

// Load a YAML file and resolve !import directives recursively.
YAML::Node Load(const std::filesystem::path& path);

// Load and deep-merge multiple YAML files in order (later files win).
// Each file is fully resolved (including !import directives) before merging.
YAML::Node Load(std::span<const std::filesystem::path> paths);

}  // namespace yaml_assembler
