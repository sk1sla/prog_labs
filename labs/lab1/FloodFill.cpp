#include "FloodFill.hpp"
#include <stack>
#include <vector>
#include <cmath>

static float color_distance(const Color& a, const Color& b) {
    float dr = a.r - b.r;
    float dg = a.g - b.g;
    float db = a.b - b.b;
    return std::sqrt(dr * dr + dg * dg + db * db);
}

void FloodFill::apply(Canvas& canvas) const {
    if (!canvas.in_bounds(seed_.x, seed_.y))
        throw std::out_of_range("FloodFill: seed point is out of bounds");

    Color target = canvas.get_pixel(seed_.x, seed_.y);
    // Nothing to do if the seed already has the fill color
    if (color_distance(target, fill_) <= eps_) return;

    int w = canvas.width();
    int h = canvas.height();
    std::vector<char> visited(static_cast<size_t>(w) * static_cast<size_t>(h), 0);
    auto seen = [&](int x, int y) -> char& {
        return visited[static_cast<size_t>(y) * static_cast<size_t>(w) + static_cast<size_t>(x)];
    };

    std::stack<Point> st;
    st.push(seed_);
    seen(seed_.x, seed_.y) = 1;

    const int dx[4] = {1, -1, 0, 0};
    const int dy[4] = {0, 0, 1, -1};

    while (!st.empty()) {
        Point p = st.top();
        st.pop();

        Color cur = canvas.get_pixel(p.x, p.y);
        if (color_distance(cur, target) > eps_) continue;

        canvas.set_pixel(p.x, p.y, fill_);

        for (int k = 0; k < 4; ++k) {
            int nx = p.x + dx[k];
            int ny = p.y + dy[k];
            if (!canvas.in_bounds(nx, ny) || seen(nx, ny)) continue;
            seen(nx, ny) = 1;
            st.push(Point{nx, ny});
        }
    }
}