#pragma once

#include <yaml-cpp/yaml.h>

#include <filesystem>
#include <span>
#include <string>
#include <vector>

namespace yaml_assembler {

// Deep-merge overlay into base. Maps are merged recursively; sequences and
// scalars in overlay replace those in base.
YAML::Node Merge(const YAML::Node& base, const YAML::Node& overlay);

class Assembler {
 public:
  // Load a single YAML file.
  YAML::Node Load(const std::filesystem::path& path);

  // Load and deep-merge multiple YAML files in order (later files win).
  YAML::Node Load(std::span<const std::filesystem::path> paths);

  // Load a YAML file and recursively resolve !ref directives.
  // !ref paths are resolved relative to the file that contains them.
  YAML::Node LoadWithIncludes(const std::filesystem::path& path);
};

}  // namespace yaml_assembler
