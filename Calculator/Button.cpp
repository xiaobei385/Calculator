#include "Button.h"

Button::Button(float x, float y, float width, float height,
    const std::string& label, const sf::Font& font,
    sf::Color defaultColor, sf::Color activeColor)
    : label(label), isHovered(false),
    defaultColor(defaultColor), hoverColor(sf::Color(80, 80, 80)),
    activeColor(activeColor) {

    // 设置按钮形状
    shape.setPosition(x, y);
    shape.setSize(sf::Vector2f(width, height));
    shape.setFillColor(defaultColor);
    shape.setOutlineColor(sf::Color(40, 40, 40));
    shape.setOutlineThickness(1);

    // 设置文字
    text.setFont(font);
    text.setString(label);
    text.setCharacterSize(20);
    text.setFillColor(sf::Color::White);

    // 文字居中
    sf::FloatRect textRect = text.getLocalBounds();
    text.setOrigin(textRect.left + textRect.width / 2.0f,
        textRect.top + textRect.height / 2.0f);
    text.setPosition(x + width / 2.0f, y + height / 2.0f);
}

void Button::draw(sf::RenderWindow& window) {
    window.draw(shape);
    window.draw(text);
}

void Button::handleEvent(const sf::Event& event, const sf::Vector2f& mousePos) {
    if (event.type == sf::Event::MouseMoved) {
        bool wasHovered = isHovered;
        isHovered = contains(mousePos);
        if (isHovered != wasHovered) {
            shape.setFillColor(isHovered ? hoverColor : defaultColor);
        }
    }
    else if (event.type == sf::Event::MouseButtonPressed) {
        if (event.mouseButton.button == sf::Mouse::Left && contains(mousePos)) {
            shape.setFillColor(activeColor);
            if (onClick) {
                onClick();
            }
        }
    }
    else if (event.type == sf::Event::MouseButtonReleased) {
        if (event.mouseButton.button == sf::Mouse::Left) {
            shape.setFillColor(isHovered ? hoverColor : defaultColor);
        }
    }
}

void Button::setOnClick(std::function<void()> callback) {
    onClick = callback;
}

void Button::setLabel(const std::string& newLabel) {
    label = newLabel;
    text.setString(newLabel);
    // 重新居中
    sf::FloatRect textRect = text.getLocalBounds();
    text.setOrigin(textRect.left + textRect.width / 2.0f,
        textRect.top + textRect.height / 2.0f);
}

void Button::setPosition(float x, float y) {
    shape.setPosition(x, y);
    sf::Vector2f size = shape.getSize();
    text.setPosition(x + size.x / 2.0f, y + size.y / 2.0f);
}

void Button::setSize(float width, float height) {
    shape.setSize(sf::Vector2f(width, height));
    sf::Vector2f pos = shape.getPosition();
    text.setPosition(pos.x + width / 2.0f, pos.y + height / 2.0f);
}

void Button::setColor(sf::Color color) {
    defaultColor = color;
    shape.setFillColor(color);
}

bool Button::contains(const sf::Vector2f& point) const {
    return shape.getGlobalBounds().contains(point);
}

std::string Button::getLabel() const {
    return label;
}