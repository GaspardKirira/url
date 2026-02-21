#pragma once
#include <string>
#include <vector>
#include <stdexcept>

namespace url
{

  /**
   * @brief Represents a parsed URL structure.
   *
   * This struct contains the main components of a URL:
   * scheme, host, port, path, query, and fragment.
   *
   * Example:
   *   https://example.com:8080/path?key=value#section
   */
  struct ParsedUrl
  {
    std::string scheme;   ///< URL scheme (e.g. "http", "https")
    std::string host;     ///< Hostname or IP address
    std::size_t port = 0; ///< Port number (0 if not specified)
    std::string path;     ///< Path component (e.g. "/users")
    std::string query;    ///< Query string (without '?')
    std::string fragment; ///< Fragment (without '#')
  };

  /**
   * @brief Parses a URL string into its components.
   *
   * This is a minimal non-RFC strict parser designed for
   * lightweight routing and internal tools.
   *
   * @param input URL string to parse
   * @return ParsedUrl structure
   *
   * @throws std::invalid_argument if URL is malformed
   */
  inline ParsedUrl parse(const std::string &input)
  {
    ParsedUrl result;

    auto scheme_pos = input.find("://");
    if (scheme_pos == std::string::npos)
      throw std::invalid_argument("Invalid URL: missing scheme");

    result.scheme = input.substr(0, scheme_pos);

    std::string remainder = input.substr(scheme_pos + 3);

    auto path_pos = remainder.find('/');
    std::string authority = remainder;
    if (path_pos != std::string::npos)
    {
      authority = remainder.substr(0, path_pos);
      result.path = remainder.substr(path_pos);
    }

    auto port_pos = authority.find(':');
    if (port_pos != std::string::npos)
    {
      result.host = authority.substr(0, port_pos);
      result.port = std::stoul(authority.substr(port_pos + 1));
    }
    else
    {
      result.host = authority;
    }

    auto query_pos = result.path.find('?');
    if (query_pos != std::string::npos)
    {
      result.query = result.path.substr(query_pos + 1);
      result.path = result.path.substr(0, query_pos);
    }

    auto fragment_pos = result.query.find('#');
    if (fragment_pos != std::string::npos)
    {
      result.fragment = result.query.substr(fragment_pos + 1);
      result.query = result.query.substr(0, fragment_pos);
    }

    return result;
  }

  /**
   * @brief Checks whether a URL string is valid.
   *
   * This function verifies that the URL contains at least a scheme and host.
   *
   * @param input URL string
   * @return true if valid
   * @return false otherwise
   */
  inline bool is_valid(const std::string &input)
  {
    try
    {
      ParsedUrl u = parse(input);
      return !u.scheme.empty() && !u.host.empty();
    }
    catch (...)
    {
      return false;
    }
  }

  /**
   * @brief Splits a URL path into segments.
   *
   * Example:
   *   "/users/42/profile" -> {"users", "42", "profile"}
   *
   * @param path URL path
   * @return Vector of segments
   */
  inline std::vector<std::string> split_path(const std::string &path)
  {
    std::vector<std::string> segments;
    std::string current;

    for (char c : path)
    {
      if (c == '/')
      {
        if (!current.empty())
        {
          segments.push_back(current);
          current.clear();
        }
      }
      else
      {
        current += c;
      }
    }

    if (!current.empty())
      segments.push_back(current);

    return segments;
  }

} // namespace url
