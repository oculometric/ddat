#pragma once

#include <glm/glm.hpp>

float fbm_random(glm::vec3 coord);

float fbm_noise(glm::vec3 coord);

float fbm(glm::vec3 _coord, int _octaves, float _lacunarity, float _gain);