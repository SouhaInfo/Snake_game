#ifndef AFFICHAGE_H
#define AFFICHAGE_H
#include "position.h"
#include<vector>
#include<ostream>
class affichage{
private:
    std::vector<std::vector<typecase>> matrice;
    coord l ;
    coord h;

public:
    affichage(coord l, coord h);
    ~affichage() = default;
    typecase acces(const position& p) const;
    void fixer(const position& p, typecase type);
    void vider();
    void afficher(std::ostream & os) const;

};

#endif // AFFICHAGE_H
