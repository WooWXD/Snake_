#include <SFML/Graphics.hpp>

int main() {
    // SFML 2.x 寫法：不需要大括號
    sf::RenderWindow window(sf::VideoMode(400, 400), "Linux SFML 測試成功！");
    
    sf::CircleShape shape(100.f);
    shape.setFillColor(sf::Color::Green);
    shape.setPosition(100.f, 100.f);

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            // 偵測視窗關閉事件
            if (event.type == sf::Event::Closed) {
                window.close();
            }

            // 偵測「按鍵按下」的事件
            if (event.type == sf::Event::KeyPressed) {
                // 判斷具體是哪個按鍵
                if (event.key.code == sf::Keyboard::Up) {
                    // 執行往上的邏輯
                    direction = UP;
                } 
                else if (event.key.code == sf::Keyboard::Down) {
                    // 執行往下的邏輯
                    direction = DOWN;
                }
            }
        }
    }
    return 0;
}