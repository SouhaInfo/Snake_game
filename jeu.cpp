#include "jeu.h"
#include<random>
jeu::jeu(coord h , coord l ):h(h), l(l)
{
    coord hmilieu= this->h /2;
    coord lmilieu = this->l/2;

    this->liste_serpent={serpent(position(lmilieu, hmilieu), 1), serpent(position(lmilieu, hmilieu), 2)};
    this->liste_serpent[0].modifier_dir(direction::bas);
    this->liste_serpent[1].modifier_dir(direction::haut);
}


void jeu::affichage_remplir(affichage& af) const
{
    for (auto ite = this->liste_bonus.begin(); ite != this->liste_bonus.end(); ite++)
    {
        ite->remplir_affichage(af);
    }
    for (auto ite = this->liste_obs.begin(); ite != this->liste_obs.end(); ite++)
    {
        ite->remplir_affichage(af);
    }
    for (auto ite = this->liste_serpent.begin(); ite != this->liste_serpent.end(); ite++)
    {
        ite->remplir_affichage(af);
    }
}

bool jeu::enmouvement_dehors(const objet_actif& oactif)const
{
    switch(oactif.dir())
    {
    case direction::bas:
        if(oactif.pos().y() == this->h -1) return true;
        break;

    case direction::haut:
        if (oactif.pos().y() == 0) return true;
        break;

    case direction::gauche:
        if (oactif.pos().x() == 0) return true;
        break;

    case direction::droite:
        if (oactif.pos().x() == this->l -1) return true;
        break;
    }
    return false;
}

bool jeu::serpent_perdu(const serpent& s) const
{
    if (this->enmouvement_dehors(s)) return true; // perdu
    for(auto ite = this->liste_obs.begin(); ite != this->liste_obs.end();ite++)
    {
        if (ite->pos().egale(s.pos())) return true;
    }
    // collision avec les serpents positions
    for(auto ite = this->liste_serpent.begin(); ite != this->liste_serpent.end();ite++)
    {
        std::list<position> q = ite->q();
        for(auto e = q.begin(); e != q.end(); e++)
        {
            if (e->egale(s.pos())) return true;
        }

    }

    return false;

}


int jeu::serpent_mange(serpent& s)
{
    unsigned int compteur= 0;
    auto ite = this->liste_bonus.begin();
    while (ite != this->liste_bonus.end())
    {
        if (s.pos().adjacent(ite->pos()))
        {
            ite = this->liste_bonus.erase(ite);
            s.set_taille(s.t() + ite->points());
            compteur += ite->points();
        }
        else
        {
            ite++;
        }
    }

    return compteur;
}

unsigned int jeu:: bonus_supprime_sortants()
{
    unsigned int compteur =0;
    auto ite = this->liste_bonus.begin();
    while(ite != this->liste_bonus.end())
    {
        if (this->enmouvement_dehors(*ite))
        {
            compteur++;
            ite = this->liste_bonus.erase(ite);
        }
        else
        {
            ite++;
        }
    }
    return compteur;
}





bool jeu::tour_de_jeu(bool db)
{
    while(!this->serpent_perdu(this->liste_serpent[0]) && !this->serpent_perdu(this->liste_serpent[1]))
    {
        liste_serpent[0].appliquer_deplacement();
        liste_serpent[1].appliquer_deplacement();
        if (db)
        {
            for(auto ite = this->liste_bonus.begin(); ite != this->liste_bonus.end(); ite++)
            {
                ite->appliquer_deplacement();
            }
        }

        this->serpent_mange(liste_serpent[0]);
        this->serpent_mange(liste_serpent[1]);
        if (this->bonus_supprime_sortants() > 0)
        {
            std::random_device rd;
            unsigned int compteur= 0;

            while (compteur !=0)
            {
                const direction dirs[] = { direction::haut, direction::bas,
                                          direction::gauche, direction::droite };
                direction d = dirs[rd() % 4];

                bonus b (position(rd() % this->l, rd()%this->h), rd()%3);
                b.modifier_dir(d);
                this->liste_bonus.push_back(b);
                compteur--;
            }
        }

    }
    return false;
}

