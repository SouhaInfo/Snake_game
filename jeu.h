#ifndef JEU_H
#define JEU_H
#include "objet.h"
class jeu
{
private:
    coord h;
    coord l ;
    std::vector<bonus> liste_bonus;
    std::vector<obstacle> liste_obs;
    std::vector<serpent> liste_serpent;

public:
    jeu(coord h, coord l);
    ~jeu() = default;
    void affichage_remplir(affichage& af) const;
    bool enmouvement_dehors(const objet_actif& oactif)const;
    bool serpent_perdu(const serpent& s) const;
    int serpent_mange(serpent& s);
    unsigned int bonus_supprime_sortants();
    bool tour_de_jeu(bool db);
};

#endif // JEU_H
