#ifndef BUTTON_H
#define BUTTON_H

#include <SFML/Graphics.hpp>
#include <string>
#include <functional>

class Button {
private:
    sf::RectangleShape shape;
    sf::Text text;
    std::string label;
    std::function<void()> onClick;
    bool isHovered;
    sf::Color defaultColor;
    sf::Color hoverColor;
    sf::Color activeColor;

public:
    // 构造函数
    Button(float x, float y, float width, float height,
        const std::string& label, const sf::Font& font,
        sf::Color defaultColor = sf::Color(60, 60, 60),
        sf::Color activeColor = sf::Color(0, 150, 200));

    // 绘制
    void draw(sf::RenderWindow& window);

    // 处理鼠标事件
    void handleEvent(const sf::Event& event, const sf::Vector2f& mousePos);

    // 设置点击回调
    void setOnClick(std::function<void()> callback);

    // 设置按钮文字
    void setLabel(const std::string& newLabel);

    // 设置按钮位置
    void setPosition(float x, float y);

    // 设置按钮大小
    void setSize(float width, float height);

    // 设置颜色
    void setColor(sf::Color color);

    // 判断是否包含某点
    bool contains(const sf::Vector2f& point) const;

    // 获取标签
    std::string getLabel() const;
};

#endif
