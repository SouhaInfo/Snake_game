#include "position.h"

position::position(coord x, coord y): x_(x), y_(y){}
coord position:: x() const
{
    return this->x_;
}
coord position:: y() const
{
    return this->y_;
}
std::string position::to_string() const
{
    return "X"+std::to_string(this->x_)+"Y"+std::to_string(this->y_);
}
bool position::egale(const position &p) const
{
    return this->x_ == p.x_ && this->y_ == p.y_;
}
bool position::adjacent(const position &p) const
{
    return (this->x_ == p.x_ && this->y_== p.y_ +1)
    || (this->x_ == p.x_ && this->y_== p.y_ -1)
        ||(this->x_ == p.x_ +1 && this->y_== p.y_)
        ||(this->x_ == p.x_ -1 && this->y_== p.y_);

}


void position:: setx(coord x)
{
    this->x_ = x;
}
void position::sety(coord y)
{
    this->y_ = y;
}