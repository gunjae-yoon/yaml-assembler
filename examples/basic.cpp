#include <array>
#include <filesystem>
#include <iostream>

#include "yaml_assembler/assembler.hpp"

int main() {
  yaml_assembler::Assembler assembler;

  // --- 1. Load a single file ---
  {
    auto node = assembler.Load("data/base.yaml");
    std::cout << "=== single load ===\n" << node << "\n\n";
  }

  // --- 2. Merge two files (overlay wins on conflict) ---
  {
    const std::array<std::filesystem::path, 2> paths{
        "data/base.yaml",
        "data/overlay.yaml",
    };
    auto merged = assembler.Load(paths);
    std::cout << "=== merged ===\n" << merged << "\n\n";
  }

  // --- 3. Load with !ref resolution ---
  {
    auto root = assembler.LoadWithIncludes("data/root.yaml");
    std::cout << "=== with refs ===\n" << root << "\n\n";
  }
}
