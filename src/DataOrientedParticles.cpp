#include "DataOrientedParticles.hpp"
#include "Data.hpp"

big_dot::big_dot() : 
    x{(static_cast<float>(screen_dim) / 2)},
    y{(static_cast<float>(screen_dim) / 2)},
    dx{0}, dy{0}, dot{size_big_dot} 
{ 
        path_trail.setPrimitiveType(sf::PrimitiveType::LineStrip);
}


data_oriented_particles ::data_oriented_particles() :
    gen(seed),
    rand_uniform_position(size_small_dot, screen_dim - size_small_dot),
    rand_uniform_velocity(-max_speed, max_speed),
    big_dot{}
{
    x.reserve(n_shapes);
    y.reserve(n_shapes);
    dx.reserve(n_shapes);
    dy.reserve(n_shapes);

    shapes.reserve(n_shapes);


    for(std::size_t i=0; i < n_shapes; i++){
        // x.emplace_back(rand_uniform_position(gen));
        // y.emplace_back(rand_uniform_position(gen));
        if(i%2 == 1){
            x.emplace_back(rand_uniform_position(gen));
            y.emplace_back((i%4 == 1) ? size_small_dot : screen_dim - size_small_dot);
        }
        else{
            x.emplace_back((i%4 == 2) ? size_small_dot : screen_dim - size_small_dot);
            y.emplace_back(rand_uniform_position(gen));
        }
        dx.emplace_back(rand_uniform_velocity(gen));
        dy.emplace_back(rand_uniform_velocity(gen));
        shapes.emplace_back(size_small_dot);
        shapes.back().setFillColor(sf::Color(100, 100, 100, 255)); 
    }

}

void data_oriented_particles::update() {
    // TODO: implement collisions for smaller particles

    const float r_small = size_small_dot;
    const float r_big = size_big_dot;

    // Total collision distance when a small dot hits the big dot
    float min_dist = r_small + r_big; 

    for (size_t i = 0; i < n_shapes; i++) {

        // Distance math between the small particle and the big particle
        float delta_x = x[i] - big_dot.x; 
        float delta_y = y[i] - big_dot.y;
        float dist_square = (delta_x * delta_x) + (delta_y * delta_y);

        if (dist_square <= min_dist * min_dist) {
            float distance = std::sqrt(dist_square);
            float overlap = min_dist - distance;

            // Normalize direction vectors pointing from Big to Small
            float nx = delta_x / distance;
            float ny = delta_y / distance;

            // Calculate relative velocities
            float r_dx = dx[i] - big_dot.dx;
            float r_dy = dy[i] - big_dot.dy;
            float vel_along_normal = (r_dx * nx) + (r_dy * ny);

            // Only resolve if they are moving towards each other
            if (vel_along_normal < 0.0f) {
                // Calculate mass ratios to distribute the displacement push
                float total_mass = mass_small_dot + mass_big_dot;
                // Heavy mass pushes small more
                float ratio_small = mass_big_dot / total_mass;   
                float ratio_big = mass_small_dot / total_mass;

                // Un-overlap them safely using the mass ratios
                x[i]       += overlap * nx * ratio_small;
                y[i]       += overlap * ny * ratio_small;
                big_dot.x  -= overlap * nx * ratio_big;
                big_dot.y  -= overlap * ny * ratio_big;

                // Real momentum impulse calculation for uneven masses
                float impulse = -(2.0f * vel_along_normal) / ((1.0f / mass_small_dot) + (1.0f / mass_big_dot));

                // Apply the velocity changes scaled inversely by their mass weights
                dx[i]       += (impulse / mass_small_dot) * nx;
                dy[i]       += (impulse / mass_small_dot) * ny;
                big_dot.dx  -= (impulse / mass_big_dot) * nx;
                big_dot.dy  -= (impulse / mass_big_dot) * ny;
            }
        }
    }

    // Append the new center point to the path trail
    big_dot.path_trail.append(sf::Vertex({big_dot.x, big_dot.y}, sf::Color::Red));

    // Cap the memory size by deleting the oldest point when it exceeds the limit
    if (big_dot.path_trail.getVertexCount() > max_trail_points) {
        // TODO: inefficinet doesnt support popback - change data structure
        for (size_t i = 1; i < big_dot.path_trail.getVertexCount(); ++i) {
            big_dot.path_trail[i - 1] = big_dot.path_trail[i];
        }
        big_dot.path_trail.resize(max_trail_points);
    }

    // update position
    for(std::size_t i=0; i <= shapes.size(); i++){
        auto& X  = (i==shapes.size()) ? big_dot.x  :  x[i];
        auto& Y  = (i==shapes.size()) ? big_dot.y  :  y[i];
        auto& DX = (i==shapes.size()) ? big_dot.dx : dx[i];
        auto& DY = (i==shapes.size()) ? big_dot.dy : dy[i];

        X += DX;
        Y += DY;

        const float p_size = (i==shapes.size()) ? size_big_dot : size_small_dot;

        if (X + p_size > screen_dim  || X < p_size ){
            DX = - DX;
        }
        if (Y + p_size > screen_dim  || Y < p_size ){
            DY = - DY;
        }

        X = std::min(X, static_cast<float>(screen_dim) - p_size);
        Y = std::min(Y, static_cast<float>(screen_dim) - p_size);
        X = std::max(X, p_size);
        Y = std::max(Y, p_size);

        if(i==shapes.size()){
            big_dot.dot.setPosition({X - p_size, Y - p_size});
        }
        else{
            shapes[i].setPosition({X - p_size, Y - p_size});
        }
    }
}

