#include "mesh_closest.h"

#include <mesh.h>

using namespace std;

void MappedMesh::buildReverseIndexBuffer()
{
    vertex_uses.resize(vertices.size());
    for (size_t i = 0; i < indices.size(); ++i)
        vertex_uses[indices[i]].push_back(i / 3);
}

void prepareOctree(OctreeNode& parent, int levels)
{
    if (levels <= 0)
        return;

    parent.is_leaf = false;
    parent.children.resize(8);

    int i = 0;
    for (auto& child : parent.children)
    {
        child.is_leaf = true;
        child.parent = &parent;
        child.half_extent = parent.half_extent / 2.0f;
        switch (i)
        {
        case 0: child.center = child.parent->center + (child.half_extent * glm::vec3{ 1, 1, 1 }); break; // PXPYPZ = 0b000
        case 1: child.center = child.parent->center + (child.half_extent * glm::vec3{ -1, 1, 1 }); break; // NXPYPZ = 0b001
        case 2: child.center = child.parent->center + (child.half_extent * glm::vec3{ 1, -1, 1 }); break; // PXNYPZ = 0b010
        case 3: child.center = child.parent->center + (child.half_extent * glm::vec3{ -1, -1, 1 }); break; // NXNYPZ = 0b011
        case 4: child.center = child.parent->center + (child.half_extent * glm::vec3{ 1, 1, -1 }); break; // PXPYNZ = 0b100
        case 5: child.center = child.parent->center + (child.half_extent * glm::vec3{ -1, 1, -1 }); break; // NXPYNZ = 0b101
        case 6: child.center = child.parent->center + (child.half_extent * glm::vec3{ 1, -1, -1 }); break; // PXNYNZ = 0b110
        case 7: child.center = child.parent->center + (child.half_extent * glm::vec3{ -1, -1, -1 }); break; // NXNYNZ = 0b111
        }
        child.max = child.center + child.half_extent;
        child.min = child.center - child.half_extent;
        ++i;
        prepareOctree(child, levels - 1);
    }
}

void MappedMesh::buildOctree()
{
    glm::vec3 bmin = { INFINITY, INFINITY, INFINITY };
    glm::vec3 bmax = -bmin;

    for (const glm::vec3& v : vertices)
    {
        bmin = glm::min(bmin, v);
        bmax = glm::max(bmax, v);
    }

    octree.center = (bmin + bmax) / 2.0f;
    octree.half_extent = (bmax - bmin) / 2.0f;
    octree.max = bmax;
    octree.min = bmin;
    prepareOctree(octree, 2);

    octree.triangles.reserve(indices.size() / 3);
    for (size_t i = 0; i < indices.size() / 3; ++i)
        octree.triangles.push_back(i);
    sortTriangles(octree);
}

bool withinBounds(glm::vec3 point, glm::vec3 min, glm::vec3 max)
{
    if (point.x > max.x || point.y > max.y || point.z > max.z)
        return false;
    if (point.x < min.x || point.y < min.y || point.z < min.z)
        return false;
    return true;
}

void MappedMesh::sortTriangles(OctreeNode& node)
{
    if (node.is_leaf)
        return;

    while (!node.triangles.empty())
    {
        size_t triangle = node.triangles[node.triangles.size() - 1];
        node.triangles.pop_back();
        
        for (auto& child : node.children)
        {
            float best_sq_dist = INFINITY;
            glm::vec3 closest_point = glm::vec3{ 0, 0, 0 };
            float best_sdf = 0;
            closestPointOnTri(triangle, child.center, best_sq_dist, closest_point, best_sdf);
            if (withinBounds(closest_point, child.min, child.max))
                child.triangles.push_back(triangle);
        }
    }

    for (auto& child : node.children)
        sortTriangles(child);
}

void MappedMesh::load(string file)
{
    // HopEngine::Mesh::readMesh("res://bunny_touchup.obj", vertices, indices);
    for (size_t i = 0; i < indices.size() - 2; i += 3)
    {
        glm::vec3 v1 = vertices[indices[i]];
        glm::vec3 v2 = vertices[indices[i + 1]];
        glm::vec3 v3 = vertices[indices[i + 2]];

        glm::vec3 a = v2 - v1;
        glm::vec3 b = v3 - v1;
        edge_vectors.push_back({ a, b });
        normals.push_back(glm::normalize(glm::cross(a, b)));
        centers.push_back((v1 + v2 + v3) / 3.0f);
    }

    buildReverseIndexBuffer();
    buildOctree();
}

// based on this https://github.com/ranjeethmahankali/galproject/blob/main/galcore/Mesh.cpp
void MappedMesh::closestPointOnTri(size_t triangle_ind, glm::vec3 test_point, float& best_sq_dist, glm::vec3& closest_point, float& best_sdf)
{
    const uint32_t i0 = indices[(triangle_ind * 3) + 0];
    const uint32_t i1 = indices[(triangle_ind * 3) + 1];
    const uint32_t i2 = indices[(triangle_ind * 3) + 2];
    const glm::vec3 v0 = vertices[i0];
    const glm::vec3 v1 = vertices[i1];
    const glm::vec3 v2 = vertices[i2];
    const glm::vec3 vs[3] = { v0, v1, v2 };

    const glm::vec3 norm = normals[triangle_ind];
    if (glm::dot(norm, norm) < 0.0001f)
        return;
    const glm::vec3 proj = norm * glm::dot((v0 - test_point), norm);
    const float sq_dist = glm::dot(proj, proj);
    if (sq_dist >= best_sq_dist)
        return;

    const glm::vec3 proj_point = test_point + proj;

    int num_failed = 0;
    for (int i = 0; i < 3; ++i)
    {
        glm::vec3 va = vs[i];
        glm::vec3 vb = vs[(i + 1) % 3];
        bool is_outside = glm::dot(glm::cross((va - proj_point), (vb - proj_point)), norm) < 0.0f;
        if (is_outside)
        {
            ++num_failed;
            glm::vec3 vl = vb - va;
            float r = glm::min(glm::max(glm::dot(vl, (proj_point - va)) / glm::length(vl), 0.0f), 1.0f);
            glm::vec3 clamped_proj_point = (vb * r) + (va * (1.0f - r));
            glm::vec3 tmp = clamped_proj_point - test_point;
            float clamped_sq_dist = glm::dot(tmp, tmp);
            if (clamped_sq_dist < best_sq_dist)
            {
                best_sq_dist = clamped_sq_dist;
                closest_point = clamped_proj_point;
                best_sdf = glm::dot((closest_point - test_point), norm);
            }
        }
        if (num_failed > 1)
            break;
    }
    if (num_failed == 0)
    {
        best_sq_dist = sq_dist;
        closest_point = proj_point;
        best_sdf = glm::dot((closest_point - test_point), norm);
    }
}

glm::vec3 getLocator(const OctreeNode& node, glm::vec3 position, vector<int>& locator)
{
    if (node.is_leaf)
        return position - node.center;

    int this_cell = 0;
    bool gx = position.x > node.center.x;
    bool gy = position.y > node.center.y;
    bool gz = position.z > node.center.z;
    this_cell = (gx ? 0b000 : 0b001)
        | (gy ? 0b000 : 0b010)
        | (gz ? 0b000 : 0b100);

    locator.push_back(this_cell);

    return getLocator(node.children[this_cell], position, locator);
}

pair<vector<size_t>::iterator, vector<size_t>::iterator> getIterators(OctreeNode& octree, const vector<int>& locator)
{
    OctreeNode* node = &octree;
    for (int i : locator)
        node = &(node->children[i]);
    return { node->triangles.begin(), node->triangles.end() };
}

void MappedMesh::closestPointInNode(const glm::vec3& vec, const vector<int>& locator, float& best_sq_dist, glm::vec3& closest_point, float& best_sdf)
{
    auto its = getIterators(octree, locator);
    for (auto it = its.first; it != its.second; ++it)
        closestPointOnTri(*it, vec, best_sq_dist, closest_point, best_sdf);
}

bool MappedMesh::moveLocator(int direction, vector<int>& locator)
{
    if (locator.empty())
        return true;

    int locator_last = locator[locator.size() - 1];
    locator.pop_back();
    int selector = 0;
    bool invert = false;
    switch (direction)
    {
    case 0: // positive x move
        selector = 0b001;
        invert = true;
        break;
    case 1: // negative x
        selector = 0b001;
        invert = false;
        break;
    case 2: // positive y
        selector = 0b010;
        invert = true;
        break;
    case 3: // negative y
        selector = 0b010;
        invert = false;
        break;
    case 4: // positive z
        selector = 0b100;
        invert = true;
        break;
    case 5: // negative z
        selector = 0b100;
        invert = false;
        break;
    }

    bool up_cond = locator_last & selector;
    if (invert)
        up_cond = !up_cond;
    bool error_cond = false;
    if (up_cond)
        error_cond = moveLocator(direction, locator);
    if (!error_cond)
        locator_last ^= selector;
    locator.push_back(locator_last);
    return error_cond;
}

float MappedMesh::closestPointSDF(glm::vec3 vec)
{
    float best_sq_dist = INFINITY;
    glm::vec3 closest_point = glm::vec3{ 0, 0, 0 };
    float best_sdf = 0;

    vector<int> locator;
    glm::vec3 position_within_locator = getLocator(octree, vec, locator);
    closestPointInNode(vec, locator, best_sq_dist, closest_point, best_sdf);
    vector<int> locator_copy = locator;
    moveLocator((position_within_locator.x > 0) ? 0 : 1, locator_copy);
    closestPointInNode(vec, locator_copy, best_sq_dist, closest_point, best_sdf);
    locator_copy = locator;
    moveLocator((position_within_locator.y > 0) ? 2 : 3, locator_copy);
    closestPointInNode(vec, locator_copy, best_sq_dist, closest_point, best_sdf);
    locator_copy = locator;
    moveLocator((position_within_locator.z > 0) ? 4 : 5, locator_copy);
    closestPointInNode(vec, locator_copy, best_sq_dist, closest_point, best_sdf);

    // TODO: if no triangles are found, expand to search the 26 quadrants around it

    return best_sdf;
}
