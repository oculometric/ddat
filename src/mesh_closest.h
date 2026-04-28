#pragma once

#include <vector>
#include <string>

#include <glm/glm.hpp>

struct OctreeNode
{
	glm::vec3 center;
	glm::vec3 half_extent;
	glm::vec3 min;
	glm::vec3 max;
	bool is_leaf = true;
	std::vector<OctreeNode> children;
	OctreeNode* parent = nullptr;
	std::vector<size_t> triangles;
};

class MappedMesh
{
private:
	// 1 per vertex
	std::vector<glm::vec3> vertices;
	std::vector<std::vector<size_t>> vertex_uses;
	// 3 per triangle
	std::vector<uint16_t> indices;
	// 1 per triangle
	std::vector<glm::vec3> normals;
	std::vector<glm::vec3> centers;
	std::vector<std::pair<glm::vec3, glm::vec3>> edge_vectors;
	OctreeNode octree;

	void buildReverseIndexBuffer();
	void buildOctree();
	void sortTriangles(OctreeNode& node);
	void closestPointOnTri(size_t triangle_ind, glm::vec3 test_point, float& best_sq_dist, glm::vec3& closest_point, float& best_sdf);
	void closestPointInNode(const glm::vec3& vec, const std::vector<int>& locator, float& best_sq_dist, glm::vec3& closest_point, float& best_sdf);
	bool moveLocator(int direction, std::vector<int>& old_locator);

public:
	void load(std::string file);
	float closestPointSDF(glm::vec3 vec);
};
