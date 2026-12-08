#pragma once

#include <iosfwd>
#include <string>

#include "Mesh.hpp"

class OBJParser
{
public:
    static Mesh parse(std::istream &input);
    static Mesh load(const std::string &path);
};
