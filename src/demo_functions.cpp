#include "demo_functions.h"

#include "mesh_closest.h"
#include "fbm.h"

#include <engine.h>

float sphereFunc(glm::vec3 v)
{
    return 1.0f - glm::length(v);
}

float fbmFunc(glm::vec3 v)
{
    return fbm(v * 2.0f, 3, 2.0f, 0.5f);
}

float asteroidFunc(glm::vec3 v)
{
    glm::vec3 factor = glm::vec3{ 0.9f, 1.0f, 0.9f };
    float rad = glm::length(v / factor);
    return (0.65f - rad) + (0.35f * fbm(((glm::normalize(v) / factor) * 1.5f) + glm::vec3{ 0, HopEngine::Engine::getEngineTime(), 0 }, 3, 3.0f, 0.15f));
}

float bumpFunc(glm::vec3 v)
{
    return (1.0f / ((v.x * v.x) + (v.y * v.y) + 1)) - v.z;
}

float cubeFunc(glm::vec3 v)
{
    glm::vec3 q = glm::abs(v) - glm::vec3{ 1.0f, 1.0f, 1.0f };
    return -(glm::length(glm::max(q, glm::vec3{ 0.0f, 0.0f, 0.0f })) + glm::min(glm::max(q.x, glm::max(q.y, q.z)), 0.0f));
}

MappedMesh bunny_mesh;
MappedMesh suzanne_mesh;

void bunnyInit()
{
    bunny_mesh.load("res/stanford_bunny/bunny_touchup.obj");
    suzanne_mesh.load("res/suzanne.obj");
}

float bunnyFunc(glm::vec3 v)
{
    return bunny_mesh.closestPointSDF(v);
}

float suzanneFunc(glm::vec3 v)
{
    return suzanne_mesh.closestPointSDF(v);
}
