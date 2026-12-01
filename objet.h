#ifndef OBJET_H
#define OBJET_H
#include <list>
#include "position.h"
#include "affichage.h"

class objet
{
private:
    position p;

public:
    objet(position p);
    virtual ~objet() = default;
    ::position pos() const;
    virtual typecase mon_type() const = 0;
    virtual void remplir_affichage(affichage& af) const; // meme comportemnt dans bonus et obstacle cest juste que mon_type chnage mais serpent va redefinir la focntion
    ::position& position_ref();
};


class objet_actif : public objet
{
private :
    direction d;

public:
    objet_actif(position p);
    virtual ~objet_actif() = default;
    direction dir() const;
    void modifier_dir(direction d);
    position nouvelle_position_direction() const;
    virtual void appliquer_deplacement();

};

class serpent : public objet_actif
{
private :
    std::list<position> queue;
    unsigned int taille;
    unsigned int id_j;
public :
    serpent(position p, unsigned int id);
    ~serpent() = default;
    typecase mon_type() const override;
    void remplir_affichage(affichage& af) const override;
    std::list<position> q() const;
    void set_taille(int t);
    unsigned int t() const;
    void appliquer_deplacement() override;

};

class bonus : public objet_actif{
private:
    unsigned int nb_points;
public:
    bonus(position p, unsigned int nb);
    ~bonus() = default;
    unsigned int points() const;
    typecase mon_type() const override;
};

class obstacle:public objet
{
private:
public:
    obstacle(position p);
    ~obstacle() = default;
    typecase mon_type() const override;

};



#endif // POSITION_H
