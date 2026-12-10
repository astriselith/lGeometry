#pragma once

#include "OBJParser.hpp"

#include <fstream>
#include <stdexcept>

#include "OBJParser.hpp"

#include <cstdint>
#include <fstream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

namespace
{
struct OBJVertexKey
{
    std::size_t position;
    std::size_t uv;
    std::size_t normal;

    bool operator==(const OBJVertexKey &other) const
    {
        return position == other.position && uv == other.uv && normal == other.normal;
    }
};

struct OBJVertexKeyHash
{
    std::size_t operator()(const OBJVertexKey &key) const
    {
        std::size_t hash = key.position;
        hash ^= key.uv + 0x9e3779b9 + (hash << 6) + (hash >> 2);
        hash ^= key.normal + 0x9e3779b9 + (hash << 6) + (hash >> 2);
        return hash;
    }
};

constexpr std::size_t missingIndex = std::numeric_limits<std::size_t>::max();

[[noreturn]] void parseError(std::size_t lineNumber, const std::string &message)
{
    throw std::runtime_error("OBJ line " + std::to_string(lineNumber) + ": " + message);
}

std::size_t resolveIndex(const std::string &value, std::size_t count, std::size_t lineNumber)
{
    std::size_t parsedLength = 0;
    long long index;
    try
    {
        index = std::stoll(value, &parsedLength);
    }
    catch (const std::exception &)
    {
        parseError(lineNumber, "invalid face index '" + value + "'");
    }

    if (parsedLength != value.size() || index == 0)
        parseError(lineNumber, "invalid face index '" + value + "'");

    if (index > 0)
    {
        const auto oneBasedIndex = static_cast<unsigned long long>(index);
        if (oneBasedIndex > count)
            parseError(lineNumber, "face index is out of range");
        return static_cast<std::size_t>(oneBasedIndex - 1);
    }

    if (count > static_cast<std::size_t>(std::numeric_limits<long long>::max()))
        parseError(lineNumber, "too many OBJ elements");
    const long long resolvedIndex = static_cast<long long>(count) + index;
    if (resolvedIndex < 0)
        parseError(lineNumber, "face index is out of range");
    return static_cast<std::size_t>(resolvedIndex);
}

OBJVertexKey parseFaceVertex(const std::string &token,
                             std::size_t positionCount,
                             std::size_t uvCount,
                             std::size_t normalCount,
                             std::size_t lineNumber)
{
    const std::size_t firstSlash = token.find('/');
    const std::size_t secondSlash = firstSlash == std::string::npos
                                        ? std::string::npos
                                        : token.find('/', firstSlash + 1);
    if (secondSlash != std::string::npos && token.find('/', secondSlash + 1) != std::string::npos)
        parseError(lineNumber, "invalid face vertex '" + token + "'");

    const std::string position = token.substr(0, firstSlash);
    if (position.empty())
        parseError(lineNumber, "missing position index in face vertex '" + token + "'");

    OBJVertexKey key{
        resolveIndex(position, positionCount, lineNumber),
        missingIndex,
        missingIndex};

    if (firstSlash != std::string::npos)
    {
        const std::size_t uvEnd = secondSlash == std::string::npos ? token.size() : secondSlash;
        const std::string uv = token.substr(firstSlash + 1, uvEnd - firstSlash - 1);
        if (!uv.empty())
            key.uv = resolveIndex(uv, uvCount, lineNumber);
    }

    if (secondSlash != std::string::npos)
    {
        const std::string normal = token.substr(secondSlash + 1);
        if (!normal.empty())
            key.normal = resolveIndex(normal, normalCount, lineNumber);
    }

    return key;
}
}


template <typename T>
Mesh<T> OBJParser<T>::parse(std::istream &input)
{
    std::vector<Vector3<T>> positions;
    std::vector<Vector2<T>> uvs;
    std::vector<Vector3<T>> normals;
    Mesh<T> mesh;
    std::vector<bool> needsNormal;
    std::unordered_map<OBJVertexKey, uint32_t, OBJVertexKeyHash> vertexIndices;

    std::string line;
    std::size_t lineNumber = 0;
    while (std::getline(input, line))
    {
        ++lineNumber;
        const std::size_t comment = line.find('#');
        if (comment != std::string::npos)
            line.erase(comment);

        std::istringstream lineStream(line);
        std::string directive;
        if (!(lineStream >> directive))
            continue;

        if (directive == "v")
        {
            Vector3<T> position;
            if (!(lineStream >> position.x >> position.y >> position.z))
                parseError(lineNumber, "invalid vertex position");
            positions.push_back(position);
        }
        else if (directive == "vt")
        {
            Vector2<T> uv;
            if (!(lineStream >> uv.x >> uv.y))
                parseError(lineNumber, "invalid texture coordinate");
            uvs.push_back(uv);
        }
        else if (directive == "vn")
        {
            Vector3<T> normal;
            if (!(lineStream >> normal.x >> normal.y >> normal.z))
                parseError(lineNumber, "invalid vertex normal");
            normals.push_back(normal);
        }
        else if (directive == "f")
        {
            std::vector<uint32_t> face;
            std::string token;
            while (lineStream >> token)
            {
                const OBJVertexKey key = parseFaceVertex(
                    token, positions.size(), uvs.size(), normals.size(), lineNumber);
                const auto existing = vertexIndices.find(key);
                if (existing != vertexIndices.end())
                {
                    face.push_back(existing->second);
                    continue;
                }

                if (mesh.vertices.size() >= std::numeric_limits<uint32_t>::max())
                    parseError(lineNumber, "too many mesh vertices");

                const Vector3<T> normal = key.normal == missingIndex
                                           ? Vector3<T>::zero()
                                           : normals[key.normal];
                const Vector2<T> uv = key.uv == missingIndex ? Vector2<T>::zero() : uvs[key.uv];
                const uint32_t meshIndex = static_cast<uint32_t>(mesh.vertices.size());
                mesh.vertices.emplace_back(
                    positions[key.position], normal, uv, Vector3<T>{1.0, 1.0, 1.0});
                needsNormal.push_back(key.normal == missingIndex);
                vertexIndices.emplace(key, meshIndex);
                face.push_back(meshIndex);
            }

            if (face.size() < 3)
                parseError(lineNumber, "face must contain at least three vertices");

            for (std::size_t i = 1; i + 1 < face.size(); ++i)
            {
                mesh.indices.push_back(face[0]);
                mesh.indices.push_back(face[i]);
                mesh.indices.push_back(face[i + 1]);
            }
        }
    }

    if (input.bad())
        throw std::runtime_error("Failed while reading OBJ input");

    std::vector<Vector3<T>> generatedNormals(mesh.vertices.size(), Vector3<T>::zero());
    for (std::size_t i = 0; i + 2 < mesh.indices.size(); i += 3)
    {
        const uint32_t a = mesh.indices[i];
        const uint32_t b = mesh.indices[i + 1];
        const uint32_t c = mesh.indices[i + 2];
        const Vector3<T> faceNormal = Vector3<T>::cross(
            mesh.vertices[b].position - mesh.vertices[a].position,
            mesh.vertices[c].position - mesh.vertices[a].position);
        if (needsNormal[a])
            generatedNormals[a] += faceNormal;
        if (needsNormal[b])
            generatedNormals[b] += faceNormal;
        if (needsNormal[c])
            generatedNormals[c] += faceNormal;
    }

    for (std::size_t i = 0; i < mesh.vertices.size(); ++i)
    {
        if (needsNormal[i] && generatedNormals[i].lengthSquared() > 0.0)
            mesh.vertices[i].normal = generatedNormals[i].normalize();
    }

    return mesh;
}

template <typename T>
Mesh<T> OBJParser<T>::load(const std::string &path)
{
    std::ifstream file(path);
    if (!file)
        throw std::runtime_error("Unable to open OBJ file: " + path);
    return parse(file);
}
