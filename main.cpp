#include <SFML/Graphics.hpp>
#include <cmath>
#include <iostream>
#include <random>
#include <optional>

const int SCREEN_WIDTH = 800;
const int SCREEN_HEIGHT = 600;
const sf::Vector2f CENTRO(250.f, 300.f);
const float RADIO_MAX = 150.f;
const float RADIO_PUNTO = 15.f;

int main() {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, 1);

    // SFML 3: VideoMode requiere sf::Vector2u obligatoriamente
    sf::RenderWindow window(sf::VideoMode({static_cast<unsigned int>(SCREEN_WIDTH), 
                                          static_cast<unsigned int>(SCREEN_HEIGHT)}), 
                            "Joystick Moneda - SFML 3");
    window.setFramerateLimit(60);

    sf::Texture texA, texB; // SFML 3: Carga de texturas sin excepciones, manejo de errores explícito
    if (!texA.loadFromFile("cara.bmp") || !texB.loadFromFile("sello.bmp")) {
        std::cerr << "Error: No se encontraron las imagenes" << std::endl;
        return 1;
    }

    // SFML 3: Sprite requiere la textura en el constructor o inicialización clara
    sf::Sprite spriteActual(texA);
    // sf::Sprite spriteActual(texA);
    
    float alto_img = 400.f;
    float escala = alto_img / static_cast<float>(texA.getSize().y);
    spriteActual.setScale({escala, escala}); // Requiere llaves {} para vector
    spriteActual.setPosition({450.f, (SCREEN_HEIGHT / 2.f) - (alto_img / 2.f)});

    sf::CircleShape circuloGuia(RADIO_MAX);
    circuloGuia.setOrigin({RADIO_MAX, RADIO_MAX});
    circuloGuia.setPosition(CENTRO);
    circuloGuia.setFillColor(sf::Color::Transparent);
    circuloGuia.setOutlineThickness(2.f);
    circuloGuia.setOutlineColor(sf::Color::White);

    sf::CircleShape punto(RADIO_PUNTO);
    punto.setOrigin({RADIO_PUNTO, RADIO_PUNTO});
    punto.setPosition(CENTRO);

    // Definición de vértices estricta
    sf::Vertex ejeX[2];
    ejeX[0].position = {CENTRO.x - RADIO_MAX, CENTRO.y};
    ejeX[0].color = sf::Color(60, 60, 65);
    ejeX[1].position = {CENTRO.x + RADIO_MAX, CENTRO.y};
    ejeX[1].color = sf::Color(60, 60, 65);

    sf::Vertex ejeY[2];
    ejeY[0].position = {CENTRO.x, CENTRO.y - RADIO_MAX};
    ejeY[0].color = sf::Color(60, 60, 65);
    ejeY[1].position = {CENTRO.x, CENTRO.y + RADIO_MAX};
    ejeY[1].color = sf::Color(60, 60, 65);

    bool click = false;

    while (window.isOpen()) {
        // SFML 3: pollEvent ahora devuelve un std::optional
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }

            if (event->is<sf::Event::MouseButtonPressed>()) {
                click = true;
            }

            if (event->is<sf::Event::MouseButtonReleased>()) {
                click = false;
                punto.setPosition(CENTRO);
                if (dis(gen) == 0) spriteActual.setTexture(texA);
                else spriteActual.setTexture(texB);
            }
        }

        if (click) {
            sf::Vector2i mPosI = sf::Mouse::getPosition(window);
            sf::Vector2f mPos(static_cast<float>(mPosI.x), static_cast<float>(mPosI.y));
            sf::Vector2f offset = mPos - CENTRO;
            float dist = std::sqrt(offset.x * offset.x + offset.y * offset.y);

            if (dist <= RADIO_MAX) {
                punto.setPosition(mPos);
            } else {
                punto.setPosition(CENTRO + (offset / dist) * RADIO_MAX);
            }
        }

        float dist_actual = std::sqrt(std::pow(punto.getPosition().x - CENTRO.x, 2) + 
                                     std::pow(punto.getPosition().y - CENTRO.y, 2));
        float ratio = dist_actual / RADIO_MAX;

        // SFML 3 ha cambiado la gestión de colores y Uint8
        uint8_t alpha = static_cast<uint8_t>(255 * ratio);
        spriteActual.setColor(sf::Color(255, 255, 255, alpha));
        
        uint8_t r = static_cast<uint8_t>(255 * ratio);
        // uint8_t r = static_cast<uint8>(255* ratio);
        // uint8_t r = static_cast<uint8>(255*ratio);
        // uint8_t r = static_cast<uint8>(255*ratio);
        // uint8_t r = static_cast<uint8>(255*ratio);
        uint8_t g = static_cast<uint8_t>(255 * (1.0f - ratio));
        punto.setFillColor(sf::Color(r, g, 50));

        window.clear(sf::Color(20, 20, 25));
        
        window.draw(ejeX, 2, sf::PrimitiveType::Lines);
        // window.draw(ejeX, 2, sf::PrimitiveType::Lines);
        // window.draw(ejeX, 2, sf::Primitive::Lines);
        window.draw(ejeY, 2, sf::PrimitiveType::Lines);
        window.draw(circuloGuia);
        window.draw(spriteActual);
        window.draw(punto);
        
        window.display();
    }

    return 0;
}