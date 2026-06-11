#include "yaml_assembler/assembler.hpp"

#include <stdexcept>
#include <string>
#include <unordered_set>

namespace yaml_assembler {

namespace {

YAML::Node DeepMerge(const YAML::Node& base, const YAML::Node& overlay) {
  if (!overlay.IsDefined() || overlay.IsNull()) return base;
  if (!base.IsDefined() || base.IsNull()) return overlay;

  if (base.IsMap() && overlay.IsMap()) {
    YAML::Node result = YAML::Clone(base);
    for (const auto& kv : overlay) {
      const std::string key = kv.first.as<std::string>();
      result[key] = DeepMerge(result[key], kv.second);
    }
    return result;
  }

  // Scalars and sequences: overlay replaces base.
  return YAML::Clone(overlay);
}

// Resolve !ref tags recursively, guarding against cycles.
YAML::Node ResolveRefs(const YAML::Node& node,
                       const std::filesystem::path& base_dir,
                       std::unordered_set<std::string>& visited) {
  if (node.IsScalar() && node.Tag() == "!ref") {
    const auto ref_path = base_dir / node.as<std::string>();
    const auto canonical = std::filesystem::canonical(ref_path).string();

    if (visited.contains(canonical)) {
      throw std::runtime_error("yaml_assembler: circular !ref detected: " +
                               canonical);
    }
    visited.insert(canonical);

    YAML::Node included = YAML::LoadFile(canonical);
    auto result = ResolveRefs(included, ref_path.parent_path(), visited);
    visited.erase(canonical);
    return result;
  }

  if (node.IsMap()) {
    YAML::Node result(YAML::NodeType::Map);
    for (const auto& kv : node) {
      result[kv.first] = ResolveRefs(kv.second, base_dir, visited);
    }
    return result;
  }

  if (node.IsSequence()) {
    YAML::Node result(YAML::NodeType::Sequence);
    for (const auto& item : node) {
      result.push_back(ResolveRefs(item, base_dir, visited));
    }
    return result;
  }

  return node;
}

}  // namespace

// ── public API ───────────────────────────────────────────────────────────────

YAML::Node Merge(const YAML::Node& base, const YAML::Node& overlay) {
  return DeepMerge(base, overlay);
}

YAML::Node Assembler::Load(const std::filesystem::path& path) {
  return YAML::LoadFile(path.string());
}

YAML::Node Assembler::Load(std::span<const std::filesystem::path> paths) {
  YAML::Node result;
  for (const auto& p : paths) {
    result = DeepMerge(result, YAML::LoadFile(p.string()));
  }
  return result;
}

YAML::Node Assembler::LoadWithIncludes(const std::filesystem::path& path) {
  const auto canonical = std::filesystem::canonical(path);
  YAML::Node root = YAML::LoadFile(canonical.string());

  std::unordered_set<std::string> visited{canonical.string()};
  return ResolveRefs(root, canonical.parent_path(), visited);
}

}  // namespace yaml_assembler
