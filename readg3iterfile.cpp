#include "readg3iterfile.h"

#include <fstream>
#include <sstream>
#include <stdexcept>

namespace {

// Escape regex special characters, e.g. '.' which is allowed in XML names.
std::string escape(const std::string& s)
{
    static const std::string special = R"(\^$.|?*+()[]{})";
    std::string r;
    for (char c : s) {
        if (special.find(c) != std::string::npos)
            r += '\\';
        r += c;
    }
    return r;
}

} // namespace

Readg3iterFile::Readg3iterFile(const std::string& filename,
                               const std::string& tag)
    : filename_(filename), tag_(tag)
{
    std::ifstream in(filename);
    if (!in)
        throw std::runtime_error("cannot open " + filename);

    std::stringstream ss;
    ss << in.rdbuf();
    text_ = ss.str();

    // <tag> or <tag attr...>, but not <tagX>; [\s\S] matches any character
    // including newline ('.' does not), *? stops at the first end tag.
    const std::string t = escape(tag);
    re_ = std::regex("<" + t + R"((?:\s[^>]*)?>([\s\S]*?)</)" + t + ">");
}

std::string Readg3iterFile::block() const
{
    std::smatch m;
    if (!std::regex_search(text_, m, re_))
        throw std::runtime_error(filename_ + ": <" + tag_ + "> not found");

    return m[1];
}
