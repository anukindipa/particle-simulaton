#include <SFML/Graphics.hpp>
#include <SFML/Graphics/CircleShape.hpp>

#include "Data.hpp"
#include "DataOrientedParticles.hpp"

int main()
{
	sf::RenderWindow window( sf::VideoMode( { screen_dim ,screen_dim } ), "SFML works!" );

    auto data = data_oriented_particles{};

	while ( window.isOpen() )
	{
		while ( const std::optional event = window.pollEvent() )
		{
			if ( event->is<sf::Event::Closed>() )
				window.close();
		}

        data.update();
		window.clear();

        for(const auto& shape: data.shapes){
            window.draw(shape);
        }

        window.draw(data.big_dot.dot);
        window.draw(data.big_dot.path_trail);
		window.display();

	}
}
