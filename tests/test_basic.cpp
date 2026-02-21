#include <url/url.hpp>
#include <cassert>
#include <iostream>

int main()
{
  using namespace url;

  auto u = parse("https://example.com:8080/users?id=42");

  assert(u.scheme == "https");
  assert(u.host == "example.com");
  assert(u.port == 8080);
  assert(u.path == "/users");
  assert(u.query == "id=42");

  assert(is_valid("https://vix.dev"));
  assert(!is_valid("invalid-url"));

  auto segments = split_path("/a/b/c");
  assert(segments.size() == 3);
  assert(segments[0] == "a");

  std::cout << "All tests passed\n";
  return 0;
}
