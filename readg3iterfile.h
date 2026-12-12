#ifndef READG3ITERFILE_H
#define READG3ITERFILE_H

#include <regex>
#include <string>

class Readg3iterFile
{
public:
    // Reads the whole file; throws std::runtime_error if it cannot be opened.
    // tag is the element name whose content block() extracts.
    Readg3iterFile(const std::string& filename, const std::string& tag);

    // Content between <tag ...> and the first following </tag>;
    // throws std::runtime_error if no such element is found.
    std::string block() const;

private:
    std::string filename_;
    std::string tag_;
    std::string text_;
    std::regex  re_;
};

#endif // READG3ITERFILE_H
