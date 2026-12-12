#include <exception>
#include <iostream>
#include <string>
#include <sstream>
#include <regex>

#include "readg3iterfile.h"

int main(int argc, char* argv[])
{
    if (argc < 2) {
        std::cerr << "usage: readg3iter file.xml\n";
        return 1;
    }

    try {
        Readg3iterFile adjustment_results(argv[1], "adjustment-results");
        std::cout << adjustment_results.block();

        std::istringstream stream(adjustment_results.block());
        std::string line;

        bool free_point = false;
        bool n_free = false;
        bool e_free = false;
        bool u_free = false;

        std::string  tag_point, tag_id, point, tag_point_end;
        while (stream >> tag_point >> tag_id >> point >> tag_point_end)
        {
            std::cout << tag_point << " " << tag_id <<  point << tag_point_end;
        }

        /*while (std::getline(stream, line)) {
            if (line.empty()) continue;

            std::string  tag_point, tag_id, point, tag_point_end;
            std::istringstream line1(line);
            line1 >> tag_point >> tag_id >> point >> tag_point_end;
            stream >>
            if (line.find("<point>")  != std::string::npos) {
                free_point = false;

                std::cout << line << "\n";

                //line = std::regex_replace(line, std::regex("<.?id>"), "");
                //std::cout << line << "\n\n";
            }



            if (line.find("</point>") != std::string::npos) {
                if (free_point) std::cout << line << "\n\n";

                free_point = n_free = e_free = u_free = false;
            }
        } */

    }
    catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }

    return 0;
}
