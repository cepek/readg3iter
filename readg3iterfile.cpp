#include "readg3iterfile.h"

#include <cctype>
#include <fstream>
#include <sstream>
#include <stdexcept>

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
}

// Plain string search, no std::regex: libstdc++ regex matching is
// recursive and overflows the stack on large blocks (several MB).
std::string Readg3iterFile::block() const
{
    const std::string open  = "<"  + tag_;
    const std::string close = "</" + tag_ + ">";

    std::string::size_type pos = 0;
    while ((pos = text_.find(open, pos)) != std::string::npos)
    {
        pos += open.size();

        // <tag> or <tag attr...>, but not <tagX>
        if (pos < text_.size() &&
            (text_[pos] == '>' ||
             std::isspace(static_cast<unsigned char>(text_[pos]))))
        {
            const auto gt = text_.find('>', pos);
            if (gt == std::string::npos)
                break;

            const auto begin = gt + 1;
            const auto end   = text_.find(close, begin);   // first end tag
            if (end == std::string::npos)
                break;

            return text_.substr(begin, end - begin);
        }
    }

    throw std::runtime_error(filename_ + ": <" + tag_ + "> not found");
}
