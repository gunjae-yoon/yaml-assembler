# yaml-assembler

C++20 라이브러리. [yaml-cpp](https://github.com/jbeder/yaml-cpp) 위에서 동작하며 `!import` 태그를 통한 파일 분리와 여러 YAML 파일의 deep-merge를 지원합니다.

## 기능

| 기능 | 설명 |
|---|---|
| `!import` 태그 | 다른 YAML 파일을 값으로 인라인 삽입 |
| Deep-merge | 여러 파일을 순서대로 병합 (뒤의 파일이 앞의 파일을 덮어씀) |
| 순환 참조 감지 | `!import` 순환이 발생하면 예외를 던짐 |

## 요구 사항

- CMake 3.20 이상
- C++20 컴파일러 (GCC 11+, Clang 13+)
- [yaml-cpp](https://github.com/jbeder/yaml-cpp) 0.7 이상

## 빌드

```bash
cmake -B build
cmake --build build
```

예제 빌드를 끄려면:

```bash
cmake -B build -DYAML_ASSEMBLER_BUILD_EXAMPLES=OFF
```

## API

```cpp
#include "yaml_assembler/assembler.hpp"

namespace yaml_assembler {

// 단일 파일 로드 — !import 태그 재귀 해석 포함
YAML::Node Load(const std::filesystem::path& path);

// 여러 파일 로드 — 각 파일을 Load()한 뒤 순서대로 deep-merge
YAML::Node Load(std::span<const std::filesystem::path> paths);

// 두 노드를 deep-merge — Map은 재귀 병합, Sequence/Scalar는 overlay가 대체
YAML::Node Merge(const YAML::Node& base, const YAML::Node& overlay);

}
```

### `!import` 태그

YAML 값 자리에 `!import <경로>`를 쓰면 해당 파일의 내용으로 대체됩니다.  
경로는 해당 파일 기준 상대 경로로 해석됩니다.

```yaml
# config.yaml
app:
  name: my-service

database: !import database.yaml
logging:  !import logging.yaml
```

```yaml
# database.yaml
host: localhost
port: 5432
```

로드 결과:

```yaml
app:
  name: my-service
database:
  host: localhost
  port: 5432
logging:
  ...
```

### Deep-merge

뒤에 전달된 파일이 앞 파일의 값을 덮어씁니다. Map 키는 재귀적으로 병합되고, Sequence와 Scalar는 통째로 대체됩니다.

```yaml
# base.yaml
app:
  name: my-service
  debug: false
database:
  host: localhost
  port: 5432
```

```yaml
# overlay.yaml
app:
  debug: true
database:
  host: prod-db.example.com
```

```cpp
const std::array<std::filesystem::path, 2> paths{"base.yaml", "overlay.yaml"};
auto node = yaml_assembler::Load(paths);
// app.name    == "my-service"   (base 유지)
// app.debug   == true           (overlay 덮어씀)
// database.host == "prod-db.example.com"
// database.port == 5432         (base 유지)
```

## 프로젝트 구조

```
yaml-assembler/
├── CMakeLists.txt
├── include/
│   └── yaml_assembler/
│       └── assembler.hpp      # 공개 API
├── src/
│   ├── CMakeLists.txt
│   └── assembler.cpp
└── examples/
    ├── CMakeLists.txt
    ├── basic.cpp
    └── data/
        ├── base.yaml
        ├── overlay.yaml
        ├── root.yaml
        └── ...
```

## 라이선스

MIT
