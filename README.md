# url

Lightweight header-only C++ URL parsing utilities.

Designed for modern C++ applications that need simple and fast URL
parsing without external dependencies.

## Installation

### Using Vix Registry

``` bash
vix add gaspardkirira/url
```

### Manual download

Download the latest release:

👉 https://github.com/GaspardKirira/url/releases

Or clone:

``` bash
git clone https://github.com/GaspardKirira/url.git
```

Add the `include/` directory to your project.

## Quick Example

``` cpp
#include <url/url.hpp>
#include <iostream>

int main()
{
  auto u = url::parse("https://example.com:8080/users?id=42");

  std::cout << "scheme: " << u.scheme << "\n";
  std::cout << "host:   " << u.host << "\n";
  std::cout << "port:   " << u.port << "\n";
  std::cout << "path:   " << u.path << "\n";
  std::cout << "query:  " << u.query << "\n";
}
```

## Features

-   Header-only
-   Zero dependencies
-   Simple URL parsing
-   Path splitting
-   URL validation
-   C++17 compatible

## What this library provides

### `parse()`

Parses a URL string into structured components.

### `is_valid()`

Lightweight validation helper.

### `split_path()`

Splits URL paths into segments.

Designed for:

-   HTTP routing
-   Micro services
-   CLI tools
-   Embedded utilities
-   Lightweight frameworks

## Example: Path Routing

``` cpp
auto segments = url::split_path("/users/42/profile");

for (const auto& s : segments)
  std::cout << s << "\n";
```

Output:
```text
    users
    42
    profile
```
## Complexity

All operations run in linear time relative to input size.

  Operation    Complexity
  ------------ ------------
  parse        O(n)
  is_valid     O(n)
  split_path   O(n)

## Design Philosophy

This is a minimal, pragmatic URL parser.

It is not a full RFC-compliant implementation.

The goal is:

-   Small size
-   Predictable behavior
-   Zero dependencies
-   Easy embedding

If you need full RFC compliance, consider using a dedicated networking
library.

## Tests

Run tests with:

``` bash
vix build
vix tests
```

## Examples

See the `examples/` directory:

-   parse_basic.cpp
-   validate.cpp
-   split_path.cpp

## Why use this URL library?

-   No heavy networking dependencies
-   Ideal for internal tooling
-   Easy to embed in Vix applications

Suitable for:

-   REST routing
-   Reverse proxies
-   CLI utilities
-   Lightweight HTTP servers

## License

MIT License.

