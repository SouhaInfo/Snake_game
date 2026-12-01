#include "affichage.h"

affichage::affichage(coord h, coord l):matrice(h,std::vector<typecase>(l,typecase::vide)),l(l), h(h)
{
}

typecase affichage::acces(const position& p) const
{
    return this->matrice[p.y()][p.x()];
}

void affichage::fixer(const position& p, typecase type)
{
    this->matrice[p.y()][p.x()] = type;
}

void affichage::vider()
{
    for(int ligne = 0; ligne < this->h; ligne++)
    {
        for (int col = 0; col < this->l; col++)
        {
            this->matrice[ligne][col] = typecase::vide;
        }
    }
}

void affichage::afficher(std::ostream& os) const
{
    for(int ligne = 0; ligne < this->h; ligne++)
    {
        for (int col = 0; col < this->l; col++)
        {
            switch(this->matrice[ligne][col])
            {
            case typecase::serpent1:
                os<<"1 ";
                break;
            case typecase::serpent2:
                os<<"2 ";
                break;

            case typecase::bonus:
                os<<"B ";
                break;
            case typecase::obstacle:
                os<<"# ";
                break;
            case typecase::vide:
                os<<" ";
                break;
            }
        }
        os<<"\n";
    }

}