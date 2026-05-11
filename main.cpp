// Gray-Scott Reaction-Diffusion System
// 蝴蝶效应: 简单化学反应规则产生复杂的自组织图案
// 初始条件微小变化 → 完全不同的发展轨迹

#include <SFML/Graphics.hpp>
#include <vector>
#include <cmath>
#include <random>
#include <iostream>

constexpr int W = 800, H = 600;
constexpr float dt = 1.0f;
constexpr float D_a = 1.0f, D_b = 0.5f;  // diffusion rates
constexpr float f = 0.055f;              // feed rate
constexpr float k = 0.062f;               // kill rate

class GrayScott {
    std::vector<std::vector<float>> A, B, A_next, B_next;
    int w, h;
public:
    GrayScott(int w, int h) : w(w), h(h) {
        A.assign(h, std::vector<float>(w, 1.0f));
        B.assign(h, std::vector<float>(w, 0.0f));
        A_next.assign(h, std::vector<float>(w, 1.0f));
        B_next.assign(h, std::vector<float>(w, 0.0f));
    }

    void seed(int cx, int cy, int r = 10) {
        std::mt19937 rng(42);
        for (int y = cy - r; y <= cy + r; ++y)
            for (int x = cx - r; x <= cx + r; ++x) {
                int dx = x - cx, dy = y - cy;
                if (dx*dx + dy*dy <= r*r) {
                    A[y][x] = 0.5f + (rng() / 2147483647.0f - 0.5f) * 0.1f;
                    B[y][x] = 0.25f + (rng() / 2147483647.0f) * 0.1f;
                }
            }
    }

    void step() {
        // Laplacian kernel
        auto lap = [&](const auto& grid, int x, int y) {
            float center = grid[y][x];
            float n = grid[(y - 1 + h) % h][x];
            float s = grid[(y + 1) % h][x];
            float e = grid[y][(x + 1) % w];
            float w_ = grid[y][(x - 1 + w) % w];
            return (n + s + e + w_ - 4.0f * center) / 4.0f;
        };

        for (int y = 0; y < h; ++y)
            for (int x = 0; x < w; ++x) {
                float a = A[y][x], b = B[y][x];
                float reaction = a * b * b;
                float la = lap(A, x, y);
                float lb = lap(B, x, y);

                A_next[y][x] = a + dt * (D_a * la - reaction + f * (1.0f - a));
                B_next[y][x] = b + dt * (D_b * lb + reaction - (k + f) * b);

                A_next[y][x] = std::max(0.0f, std::min(1.0f, A_next[y][x]));
                B_next[y][x] = std::max(0.0f, std::min(1.0f, B_next[y][x]));
            }

        std::swap(A, A_next);
        std::swap(B, B_next);
    }

    sf::Image render() const {
        sf::Image img;
        img.create(w, h);
        for (int y = 0; y < h; ++y)
            for (int x = 0; x < w; ++x) {
                float b = B[y][x];
                // Color map: black → blue → magenta → yellow → white
                sf::Color c;
                if (b < 0.25f) {
                    c.r = static_cast<sf::Uint8>(b * 4 * 100);
                    c.g = 0;
                    c.b = static_cast<sf::Uint8>(50 + b * 4 * 100);
                } else if (b < 0.5f) {
                    c.r = static_cast<sf::Uint8>(100 + (b - 0.25f) * 4 * 155);
                    c.g = 0;
                    c.b = static_cast<sf::Uint8>(150 - (b - 0.25f) * 4 * 100);
                } else if (b < 0.75f) {
                    c.r = 255;
                    c.g = static_cast<sf::Uint8>((b - 0.5f) * 4 * 255);
                    c.b = static_cast<sf::Uint8>(50 - (b - 0.5f) * 4 * 50);
                } else {
                    c.r = 255;
                    c.g = 255;
                    c.b = static_cast<sf::Uint8>(100 + (b - 0.75f) * 4 * 155);
                }
                img.setPixel(x, y, c);
            }
        return img;
    }

    int getW() const { return w; }
    int getH() const { return h; }
};

int main() {
    std::cout << "Gray-Scott Reaction-Diffusion System\n";
    std::cout << "Press SPACE to change pattern, R to reset, Q to quit\n";

    GrayScott gs(W, H);

    // Seed multiple starting points with tiny variations
    gs.seed(W/2, H/2, 12);
    gs.seed(W/3, H/3, 8);
    gs.seed(2*W/3, 2*H/3, 8);

    sf::RenderWindow window(sf::VideoMode(W, H), "Gray-Scott Reaction-Diffusion");
    window.setFramerateLimit(60);

    sf::Texture tex;
    tex.create(W, H);
    sf::Sprite sprite;

    int frame = 0;
    bool paused = false;
    float speed = 1.0f;

    while (window.isOpen()) {
        sf::Event ev;
        while (window.pollEvent(ev)) {
            if (ev.type == sf::Event::Closed) window.close();
            if (ev.type == sf::Event::KeyPressed) {
                if (ev.key.code == sf::Keyboard::Q) window.close();
                if (ev.key.code == sf::Keyboard::Space) paused = !paused;
                if (ev.key.code == sf::Keyboard::R) {
                    gs = GrayScott(W, H);
                    gs.seed(W/2, H/2, 12);
                    gs.seed(W/3, H/3, 8);
                    gs.seed(2*W/3, 2*H/3, 8);
                    frame = 0;
                }
                if (ev.key.code == sf::Keyboard::Up) speed = std::min(speed * 1.5f, 10.0f);
                if (ev.key.code == sf::Keyboard::Down) speed = std::max(speed / 1.5f, 0.1f);
            }
        }

        if (!paused) {
            for (int i = 0; i < static_cast<int>(speed); ++i)
                gs.step();
            frame += static_cast<int>(speed);
        }

        tex.update(gs.render());
        sprite.setTexture(tex);
        window.draw(sprite);

        // Info overlay removed for compatibility
        window.display();
    }
    return 0;
}