#pragma once

class Canvas;

// Abstract shape interface
class IShape {
public:
    virtual ~IShape() = default;
    virtual void draw(Canvas& canvas) const = 0;
};