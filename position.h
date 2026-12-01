#ifndef POSITION_H
#define POSITION_H
#include<string>
enum class direction{
    haut, bas, gauche, droite
};

enum class typecase{
    serpent1, serpent2, obstacle,bonus, vide
};


using coord = unsigned short;
class position{
private:
    coord x_;
    coord y_ ;

public:
    position(coord x, coord y);
    ~position() = default;
    coord x() const;
    coord y() const;
    std::string to_string() const;
    bool egale(const position &p) const;
    bool adjacent(const position &p) const;
    void setx(coord x) ;
    void sety(coord y);


};


#endif // POSITION_H
