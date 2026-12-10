#pragma once

#include <iosfwd>
#include <type_traits>
#include <string>

#include "Mesh.hpp"

template <typename T>
class OBJParser
{
    static_assert(std::is_arithmetic_v<T>, "OBJParser<T> requires an arithmetic type");
public:
    static Mesh<T> parse(std::istream &input);
    static Mesh<T> load(const std::string &path);
};

using OBJParserF = OBJParser<float>;
using OBJParserD = OBJParser<double>;

#include "OBJParser.tpp"
