#include <url/url.hpp>
#include <iostream>

int main()
{
  const std::string input = "https://example.com:8080/users?id=42#profile";

  auto u = url::parse(input);

  std::cout << "Scheme:   " << u.scheme << "\n";
  std::cout << "Host:     " << u.host << "\n";
  std::cout << "Port:     " << u.port << "\n";
  std::cout << "Path:     " << u.path << "\n";
  std::cout << "Query:    " << u.query << "\n";
  std::cout << "Fragment: " << u.fragment << "\n";

  return 0;
}
