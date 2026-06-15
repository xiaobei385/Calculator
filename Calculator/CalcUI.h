#ifndef CALC_UI_H
#define CALC_UI_H
#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>
#include "Button.h"
#include "Calculator.h"

class CalcUI {
private:
    sf::RenderWindow window; // 这里必须是 sf::RenderWindow
    sf::Font font;
    std::vector<Button> buttons;
    std::unique_ptr<Calculator> currentCalculator;
    sf::Text expressionText;
    sf::Text resultText;
    sf::Text memoryText;

    std::string currentInput;
    std::string fullExpression;
    bool waitingForOperand;

    enum class Mode { STANDARD, SCIENTIFIC, PROGRAMMER };
    Mode currentMode;
    bool needSwitchMode;
    Mode pendingMode;

public:
    CalcUI();
    void run();

private:
    void initWindow();
    bool loadFont();
    void createButtons();
    void createStandardButtons();
    void createScientificButtons();
    void createProgrammerButtons();
    void handleEvents();
    void updateDisplay();
    void draw();

    void onNumberClick(const std::string& num);
    void onOperatorClick(const std::string& op);
    void onFunctionClick(const std::string& func);
    void onEqualsClick();
    void onClearClick();
    void onClearEntryClick();
    void onBackspaceClick();
    void onMemoryClick(const std::string& memOp);
    void onModeSwitch(Mode mode);
    void switchMode(Mode mode);
    void clearAll();
};

#endif