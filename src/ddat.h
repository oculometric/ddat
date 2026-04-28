#pragma once

#include <map>
#include <array>
#include <queue>
#include <cstdint>
#include <glm/glm.hpp>

typedef float ValueType;
typedef uint16_t IndexType;

class Generator
{
private:
    struct Corner
    {
        glm::vec3 position;
        ValueType value;
        IndexType faces[14];
    };

    struct Face
    {
        IndexType corners[3];
        uint8_t growth_direction;
        IndexType other_side_vertex;
    };

private:
    std::queue<Face> growable_faces;
    std::vector<Corner> participating_corners;
    std::vector<glm::vec3> vertices;

public:
    Generator();

    void step();

private:
};