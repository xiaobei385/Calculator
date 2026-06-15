#include "CalcUI.h"
#include "StandardCalculator.h"
#include "ScientificCalculator.h"
#include "ProgrammerCalculator.h"
#include <iostream>

CalcUI::CalcUI()
    : window(sf::RenderWindow(sf::VideoMode(800, 700), "Calculator")), // 窗口高度改为700
    waitingForOperand(false),
    currentMode(Mode::STANDARD),
    needSwitchMode(false),
    pendingMode(Mode::STANDARD),
    currentCalculator(std::make_unique<StandardCalculator>())
{
    initWindow();
}

void CalcUI::initWindow() {
    window.setFramerateLimit(60);
    if (!loadFont()) {
        std::cerr << "Failed to load font!" << std::endl;
    }

    expressionText.setFont(font);
    expressionText.setCharacterSize(20);
    expressionText.setFillColor(sf::Color(150, 150, 150));
    expressionText.setPosition(20, 20);

    resultText.setFont(font);
    resultText.setCharacterSize(48);
    resultText.setFillColor(sf::Color(255, 255, 255));
    resultText.setPosition(20, 50);

    memoryText.setFont(font);
    memoryText.setCharacterSize(16);
    memoryText.setFillColor(sf::Color(100, 100, 100));
    memoryText.setPosition(20, 100);

    switchMode(Mode::STANDARD);
}

bool CalcUI::loadFont() {
    if (font.loadFromFile("C:/Windows/Fonts/msyh.ttc")) return true;
    if (font.loadFromFile("C:/Windows/Fonts/simsun.ttc")) return true;
    if (font.loadFromFile("C:/Windows/Fonts/simhei.ttf")) return true;
    if (font.loadFromFile("C:/Windows/Fonts/arial.ttf")) return true;

    std::cerr << "Warning: Failed to load any font!" << std::endl;
    return false;
}

void CalcUI::run() {
    while (window.isOpen()) {
        handleEvents();

        if (needSwitchMode) {
            needSwitchMode = false;
            switchMode(pendingMode);
        }

        window.clear(sf::Color(30, 30, 30));
        draw();
        window.display();
    }
}

void CalcUI::handleEvents() {
    sf::Event event;
    sf::Vector2f mousePos = window.mapPixelToCoords(sf::Mouse::getPosition(window));

    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            window.close();
            return;
        }
        for (auto& button : buttons) {
            button.handleEvent(event, mousePos);
        }
    }
}

void CalcUI::updateDisplay() {
    expressionText.setString(fullExpression);
    resultText.setString(currentInput.empty() ? "0" : currentInput);

    if (currentCalculator) {
        double mem = currentCalculator->memoryRecall();
        if (mem != 0) {
            memoryText.setString("M: " + std::to_string(mem));
        }
        else {
            memoryText.setString("");
        }
    }
}

void CalcUI::draw() {
    sf::RectangleShape displayBg(sf::Vector2f(760, 100));
    displayBg.setPosition(20, 10);
    displayBg.setFillColor(sf::Color(50, 50, 50));
    window.draw(displayBg);

    window.draw(expressionText);
    window.draw(resultText);
    window.draw(memoryText);

    for (auto& button : buttons) {
        button.draw(window);
    }
}

void CalcUI::createButtons() {
    buttons.clear();
    switch (currentMode) {
    case Mode::STANDARD:
        createStandardButtons();
        break;
    case Mode::SCIENTIFIC:
        createScientificButtons();
        break;
    case Mode::PROGRAMMER:
        createProgrammerButtons();
        break;
    }
}

void CalcUI::createStandardButtons() {
    buttons.emplace_back(20, 120, 100, 30, "STD", font, sf::Color(0, 150, 200));
    buttons.back().setOnClick([this]() { onModeSwitch(Mode::STANDARD); });

    buttons.emplace_back(130, 120, 100, 30, "SCI", font);
    buttons.back().setOnClick([this]() { onModeSwitch(Mode::SCIENTIFIC); });

    buttons.emplace_back(240, 120, 100, 30, "PROG", font);
    buttons.back().setOnClick([this]() { onModeSwitch(Mode::PROGRAMMER); });

    float memY = 160;
    std::vector<std::string> memOps = { "MC", "MR", "M+", "M-", "MS" };
    for (size_t i = 0; i < memOps.size(); ++i) {
        std::string op = memOps[i];
        buttons.emplace_back(20 + i * 85, memY, 80, 30, op, font);
        buttons.back().setOnClick([this, op]() { onMemoryClick(op); });
    }

    float startY = 200;
    float btnW = 90, btnH = 50;
    std::vector<std::vector<std::string>> layout = {
        {"CE", "C", "DEL", "/"},
        {"7", "8", "9", "*"},
        {"4", "5", "6", "-"},
        {"1", "2", "3", "+"},
        {"+/-", "0", ".", "="}
    };

    for (size_t row = 0; row < layout.size(); ++row) {
        for (size_t col = 0; col < layout[row].size(); ++col) {
            std::string label = layout[row][col];
            float x = 20 + col * 100;
            float y = startY + row * 60;
            sf::Color color(60, 60, 60);
            if (label == "=") color = sf::Color(0, 150, 200);

            buttons.emplace_back(x, y, btnW, btnH, label, font, color);
            if (label >= "0" && label <= "9") {
                buttons.back().setOnClick([this, label]() { onNumberClick(label); });
            }
            else if (label == "CE") {
                buttons.back().setOnClick([this]() { onClearEntryClick(); });
            }
            else if (label == "C") {
                buttons.back().setOnClick([this]() { onClearClick(); });
            }
            else if (label == "DEL") {
                buttons.back().setOnClick([this]() { onBackspaceClick(); });
            }
            else if (label == "=") {
                buttons.back().setOnClick([this]() { onEqualsClick(); });
            }
            else {
                buttons.back().setOnClick([this, label]() { onOperatorClick(label); });
            }
        }
    }
}

void CalcUI::createScientificButtons() {
    createStandardButtons();
    float startX = 430;
    float startY = 200;
    float btnW = 80, btnH = 40;
    std::vector<std::vector<std::string>> sciLayout = {
        {"sin", "cos", "tan"},
        {"log", "ln", "pow"},
        {"sqrt", "n!", "pi"},
        {"(", ")", "e"}
    };

    for (size_t row = 0; row < sciLayout.size(); ++row) {
        for (size_t col = 0; col < sciLayout[row].size(); ++col) {
            std::string label = sciLayout[row][col];
            float x = startX + col * 90;
            float y = startY + row * 50;
            buttons.emplace_back(x, y, btnW, btnH, label, font);
            buttons.back().setOnClick([this, label]() { onFunctionClick(label); });
        }
    }
}

void CalcUI::createProgrammerButtons() {
    buttons.emplace_back(20, 120, 100, 30, "STD", font);
    buttons.back().setOnClick([this]() { onModeSwitch(Mode::STANDARD); });

    buttons.emplace_back(130, 120, 100, 30, "SCI", font);
    buttons.back().setOnClick([this]() { onModeSwitch(Mode::SCIENTIFIC); });

    buttons.emplace_back(240, 120, 100, 30, "PROG", font, sf::Color(0, 150, 200));
    buttons.back().setOnClick([this]() { onModeSwitch(Mode::PROGRAMMER); });

    std::vector<std::string> bases = { "HEX", "DEC", "OCT", "BIN" };
    for (size_t i = 0; i < bases.size(); ++i) {
        std::string base = bases[i];
        buttons.emplace_back(20 + i * 100, 160, 90, 30, base, font);
        buttons.back().setOnClick([this, base]() {
            auto* progCalc = dynamic_cast<ProgrammerCalculator*>(currentCalculator.get());
            if (!progCalc) return;
            if (base == "HEX") progCalc->setBase(NumberBase::HEX);
            else if (base == "DEC") progCalc->setBase(NumberBase::DEC);
            else if (base == "OCT") progCalc->setBase(NumberBase::OCT);
            else if (base == "BIN") progCalc->setBase(NumberBase::BIN);
            });
    }

    float startY = 200;
    float btnW = 90, btnH = 50;
    std::vector<std::vector<std::string>> progLayout = {
        {"CE", "C", "DEL", "/"},
        {"AND", "OR", "NOT", "XOR"},
        {"<<", ">>", "A", "B"},
        {"C", "D", "E", "F"},
        {"7", "8", "9", "*"},
        {"4", "5", "6", "-"},
        {"1", "2", "3", "+"},
        {"0", ".", "=", ""}
    };

    for (size_t row = 0; row < progLayout.size(); ++row) {
        for (size_t col = 0; col < progLayout[row].size(); ++col) {
            std::string label = progLayout[row][col];
            if (label.empty()) continue;

            float x = 20 + col * 100;
            float y = startY + row * 60;
            float width = btnW;

            // 最后一行的 = 按钮跨列
            if (row == progLayout.size() - 1 && label == "=") {
                width = 190;
            }

            sf::Color color(60, 60, 60);
            if (label == "=") color = sf::Color(0, 150, 200);

            buttons.emplace_back(x, y, width, btnH, label, font, color);
            if (label >= "0" && label <= "9") {
                buttons.back().setOnClick([this, label]() { onNumberClick(label); });
            }
            else if (label == "=") {
                buttons.back().setOnClick([this]() { onEqualsClick(); });
            }
            else if (label == "CE") {
                buttons.back().setOnClick([this]() { onClearEntryClick(); });
            }
            else if (label == "C") {
                buttons.back().setOnClick([this]() { onClearClick(); });
            }
            else if (label == "DEL") {
                buttons.back().setOnClick([this]() { onBackspaceClick(); });
            }
            else {
                buttons.back().setOnClick([this, label]() { onOperatorClick(label); });
            }
        }
    }
}

void CalcUI::onNumberClick(const std::string& num) {
    if (waitingForOperand) {
        currentInput = num;
        waitingForOperand = false;
    }
    else {
        if (currentInput == "0" && num != ".") {
            currentInput = num;
        }
        else {
            currentInput += num;
        }
    }
    updateDisplay();
}

void CalcUI::onOperatorClick(const std::string& op) {
    if (!currentInput.empty()) {
        if (currentMode == Mode::PROGRAMMER) {
            if (op == "AND" || op == "OR" || op == "XOR") {
                fullExpression += currentInput + " " + op + " ";
            }
            else if (op == "NOT") {
                fullExpression += "NOT " + currentInput + " ";
            }
            else if (op == "<<") {
                fullExpression += currentInput + "<<";
            }
            else if (op == ">>") {
                fullExpression += currentInput + ">>";
            }
            else {
                fullExpression += currentInput + " " + op + " ";
            }
        }
        else {
            fullExpression += currentInput + " " + op + " ";
        }
        currentInput = "";
        waitingForOperand = true;
    }
    updateDisplay();
}

void CalcUI::onFunctionClick(const std::string& func) {
    if (func == "pi") {
        currentInput = "3.14159265359";
        waitingForOperand = true;
    }
    else if (func == "e") {
        currentInput = "2.71828182846";
        waitingForOperand = true;
    }
    else if (func == "n!") {
        fullExpression += "fact(";
        waitingForOperand = false;
    }
    else if (func == "pow") {
        fullExpression += currentInput + "^";
        currentInput = "";
        waitingForOperand = false;
    }
    else if (func == "(" || func == ")") {
        fullExpression += func;
        waitingForOperand = false;
    }
    else {
        fullExpression += func + "(";
        waitingForOperand = false;
    }
    updateDisplay();
}

void CalcUI::onEqualsClick() {
    if (!fullExpression.empty() && fullExpression.back() == '(') {
        fullExpression += currentInput + ")";
    }
    else if (!currentInput.empty()) {
        fullExpression += currentInput;
    }

    try {
        if (currentCalculator) {
            double result = currentCalculator->evaluate(fullExpression);
            currentInput = std::to_string(result);

            if (!currentInput.empty()) {
                size_t dotPos = currentInput.find('.');
                if (dotPos != std::string::npos) {
                    currentInput.erase(currentInput.find_last_not_of('0') + 1, std::string::npos);
                    if (!currentInput.empty() && currentInput.back() == '.') {
                        currentInput.pop_back();
                    }
                }
            }
        }
    }
    catch (const std::exception&) {
        currentInput = "Error";
    }

    fullExpression = "";
    waitingForOperand = true;
    updateDisplay();
}

void CalcUI::onClearClick() {
    clearAll();
    updateDisplay();
}

void CalcUI::onClearEntryClick() {
    currentInput = "";
    updateDisplay();
}

void CalcUI::onBackspaceClick() {
    if (!currentInput.empty()) {
        currentInput.pop_back();
        if (currentInput.empty()) currentInput = "0";
    }
    updateDisplay();
}

void CalcUI::onMemoryClick(const std::string& memOp) {
    if (!currentCalculator) return;

    if (memOp == "MC") {
        currentCalculator->memoryClear();
    }
    else if (memOp == "MR") {
        currentInput = std::to_string(currentCalculator->memoryRecall());
    }
    else if (memOp == "M+") {
        if (!currentInput.empty()) {
            currentCalculator->memoryAdd(std::stod(currentInput));
        }
    }
    else if (memOp == "M-") {
        if (!currentInput.empty()) {
            currentCalculator->memorySubtract(std::stod(currentInput));
        }
    }
    else if (memOp == "MS") {
        if (!currentInput.empty()) {
            currentCalculator->memoryStore(std::stod(currentInput));
        }
    }
    updateDisplay();
}

void CalcUI::onModeSwitch(Mode mode) {
    needSwitchMode = true;
    pendingMode = mode;
}

void CalcUI::switchMode(Mode mode) {
    currentMode = mode;
    switch (mode) {
    case Mode::STANDARD:
        currentCalculator = std::make_unique<StandardCalculator>();
        break;
    case Mode::SCIENTIFIC:
        currentCalculator = std::make_unique<ScientificCalculator>();
        break;
    case Mode::PROGRAMMER:
        currentCalculator = std::make_unique<ProgrammerCalculator>();
        break;
    }
    clearAll();
    createButtons();
    updateDisplay();
}

void CalcUI::clearAll() {
    currentInput = "";
    fullExpression = "";
    waitingForOperand = false;
}