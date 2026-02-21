#include <url/url.hpp>
#include <iostream>

int main()
{
  std::string good = "https://vix.dev";
  std::string bad = "not-a-url";

  std::cout << good << " valid? "
            << (url::is_valid(good) ? "yes" : "no") << "\n";

  std::cout << bad << " valid? "
            << (url::is_valid(bad) ? "yes" : "no") << "\n";

  return 0;
}
