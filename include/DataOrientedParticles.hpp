#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/Graphics/CircleShape.hpp>

#include <vector>
#include <random>

struct BigDot {
  float x, y;
  float dx, dy;

  sf::CircleShape dot;

  // Container to hold trail line points
  // TODO: swap for something more efficient
  sf::VertexArray path_trail;

  BigDot();
};

struct DataOrientedParticles {
  std::vector<float> x, y, dx, dy;
  std::vector<sf::CircleShape> shapes;

  std::uint32_t seed = 0x676767;
  std::mt19937 gen;

  std::uniform_real_distribution<float> rand_uniform_position;
  std::uniform_real_distribution<float> rand_uniform_velocity;

  struct BigDot big_dot;

  DataOrientedParticles();

  void update();
};
