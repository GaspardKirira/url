#include <url/url.hpp>
#include <iostream>

int main()
{
  auto segments = url::split_path("/users/42/profile");

  for (const auto &s : segments)
    std::cout << s << "\n";

  return 0;
}
