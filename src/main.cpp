#include <SFML/Graphics.hpp>
#include "../include/config.h"
#include "structs.cpp"
#include <iostream>

void event_handling(sf::RenderWindow &window)
{
    while (const std::optional event = window.pollEvent())
    {
        if (event->is<sf::Event::Closed>())
            window.close();
    }
}

void draw(sf::RenderWindow &window)
{
    // std::array<sf::Vertex, 2> line;
    sf::Vertex start_pos;
    int prev_y, y, x;
    std::function<double(double)> function;
    sf::Color color;
    for (auto function_scope : functions)  // todo по очереди показывающиеся функции через changing parameter
    {
        function = function_scope.function;
        color = function_scope.color;
        prev_y = -round(function(-OFFSET_HORIZONTAL)) +OFFSET_VERTICAL;
        // std::cout << function(x - OFFSET_HORIZONTAL) << ' ' << -round(function(x - OFFSET_HORIZONTAL)) << ' ' << -round(function(x - OFFSET_HORIZONTAL)) + OFFSET_HORIZONTAL << '\n';
        for (x = 1; x < WIDTH; ++x)
        {
            y = -round(function(x - OFFSET_HORIZONTAL)) + OFFSET_VERTICAL;
            if (!isfinite(y)) continue;

            auto end_pos = sf::Vertex{sf::Vector2f(x, y)};            // check profiler and optimize
            start_pos = isfinite(prev_y) ? sf::Vertex{sf::Vector2f(x - 1, prev_y)} : end_pos;

            start_pos.color = color;
            window.draw(new sf::Vertex[]{start_pos, end_pos}, 2, sf::PrimitiveType::Lines); // todo check RAM-leak, maybe may optimize (create array of vertex and render 1 time)

            prev_y = y;
        }
    }
}

int main()
{
    sf::ContextSettings settings;
    settings.antiAliasingLevel = 8;
    sf::RenderWindow window(sf::VideoMode({WIDTH, HEIGHT}), "GraphicDrawer BIV252 Nikishin Arseniy", sf::State::Windowed, settings);

    while (window.isOpen())
    {
        event_handling(window);
        window.clear();
        draw(window);
        window.display();
    }

    return 0;
}