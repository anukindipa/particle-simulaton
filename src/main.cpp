#include <SFML/Graphics/CircleShape.hpp>
#include <cstddef>
#include <print>

#include "Data.hpp"
#include "DataOrientedParticles.hpp"

// TODO: move to other files
class FpsCounter {
 private:
  sf::Clock fps_clock;
  size_t frame_count{};
  double fps{};
  double elapsed_time{};

 public:
  double update_clock() {
    frame_count++;

    double delta_time = fps_clock.restart().asSeconds();
    elapsed_time += delta_time;
    if (elapsed_time >= 1.0f) {
      fps = frame_count / elapsed_time;

      elapsed_time = 0;
      frame_count = 0;

      std::println("FPS: {:.1f}", fps);
    }

    return delta_time;
  }
};

int main() {
  sf::RenderWindow window(sf::VideoMode({screen_dim, screen_dim}), "Particles");
  // window.setFramerateLimit(60);

  auto data = data_oriented_particles{};
  auto fps_counter = FpsCounter{};

  while (window.isOpen()) {
    while (const std::optional event = window.pollEvent()) {
      if (event->is<sf::Event::Closed>()) window.close();
    }

    data.update();
    window.clear();

    for (const auto& shape : data.shapes) {
      window.draw(shape);
    }

    window.draw(data.big_dot.dot);
    window.draw(data.big_dot.path_trail);
    window.display();

    fps_counter.update_clock();
  }
}
