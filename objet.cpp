#include "objet.h"

#include<iostream>
objet::objet(position p):p(p){}
objet_actif::objet_actif(position p):objet(p){}
serpent::serpent(position p, unsigned int id):objet_actif(p),taille(1){

    if(id == 1 || id==2)
    {
        this->id_j = id;
    }
    else
    {
        std::cout<<"Le mauvais num de joueur!";
    }
}


bonus::bonus(position p,unsigned int nb):objet_actif(p), nb_points(nb){}
obstacle::obstacle(position p):objet(p){}

position objet::pos() const
{
    return this->p;
}

unsigned int bonus::points() const{
    return this->nb_points;
}

typecase  serpent::mon_type() const
{
    return (this->id_j == 1)? typecase::serpent1 : typecase::serpent2;
}

typecase bonus::mon_type() const
{
    return typecase::bonus;
}

typecase obstacle::mon_type() const
{
    return typecase::obstacle;
}

direction objet_actif:: dir() const
{
    return this->d;
}

void objet_actif::modifier_dir(direction d)
{
    this->d = d;
}

position& objet::position_ref()
{
    return this->p;
}

position objet_actif::nouvelle_position_direction()const
{
    coord x = this->pos().x();
    coord y = this->pos().y();

    switch (this->d)
    {
    case direction::gauche:
        x= this->pos().x() -1;
        break;

    case direction::droite:
        x= this->pos().x() +1;
        break;

    case direction::bas:
        y= this->pos().y() +1;
        break;


    case direction::haut:
        x= this->pos().x() - 1;
        break;
    }

    return position(x,y);

}

void objet_actif::appliquer_deplacement() // bonus appelle ca directement
{
    coord new_x = this->nouvelle_position_direction().x();
    coord new_y = this->nouvelle_position_direction().y();
    this->position_ref().setx(new_x);
    this->position_ref().sety(new_y);
}

void serpent::appliquer_deplacement()
{
 // nouvelle position
    position p = this->nouvelle_position_direction(); // donne la nouvelle position
    this->position_ref().setx(p.x()); // remplacer lancienne par la nouvelle
    this->position_ref().sety(p.y());
    if (this->queue.size() >= this->taille) this->queue.pop_back();
    else this->queue.push_front(this->position_ref()); // ajouter la tete dans la queue
}


//void objet::remplir_pos(affichage& af) const
//{
    // af.fixer(this->pos(), this->mon_type());
//}



void objet::remplir_affichage(affichage& af) const
{
    af.fixer(this->pos(), this->mon_type());  // pour bonus et obstacle et le debut de serpent

}

void serpent::remplir_affichage(affichage& af) const
{
    objet::remplir_affichage(af); // tete
    // faire le tour sur la queue
    for(auto ite = this->queue.begin(); ite !=this->queue.end(); ite++)
    {
        af.fixer(position(ite->x(), ite->y()), this->mon_type());
    }
}

void serpent::set_taille(int t)
{
    this->taille = t;

}

std::list<position> serpent::q() const
{
    return this->queue;
}


unsigned int serpent::t() const
{
    return this->taille;
}




