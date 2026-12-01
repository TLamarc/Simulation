#include <stdio.h>

struct ObjetGraphique
{
    struct MetaObjetGraphique* myClass;
    int x;
    int y;
};

struct MetaObjetGraphique
{
    // Methodes d'instances
    void (*setX)(int, struct ObjetGraphique* this) ;
    void (*setY)(int, struct ObjetGraphique* this) ;
    int (*getX)(struct ObjetGraphique* this) ;
    int (*getY)(struct ObjetGraphique* this) ;
    // Attributs de classe
    int NbObjetGraphique;
    // Methodes de classe 
    int (*GetNbObjetGraphique)(void);
    // Constructeur de la classe 
    void (*ConstructeurObjetGraphique)(struct ObjetGraphique* this);
};

struct Cercle
{
    struct ObjetGraphique superClasse ;
    struct MetaCercle * myClass ;
    int rayon ;
} ;

struct Rectangle
{
    struct ObjetGraphique superClasse ;
    struct MetaRectangle * myClass ;
    int largeur ;
    int hauteur ;
} ;

struct MetaCercle
{
    struct MetaObjetGraphique * superMetaClasse ;
    // Methodes d'instances
    void (*setRayon)( int, struct Cercle* this) ;
    int (*getRayon)(struct Cercle* this) ;
    // Constructeur de la classe 
    void (*ConstructeurCercle)(struct Cercle* this)
} ;

struct MetaRectangle
{
struct MetaObjetGraphique * superMetaClasse ;
// Methodes d'instances
void (*setLargeur)(int, struct Rectangle* this) ;
void (*setHauteur)(int, struct Rectangle* this) ;
int (*getLargeur)(struct Rectangle* thisis1) ;
int (*getHauteur)(struct Rectangle* this) ;
// Constructeur de la classe 
void (*ConstructeurRectangle)(struct Rectangle* this)
} ;
 

// Une fonction globale pour la meta-classe
struct MetaObjetGraphique LeMetaObjetGraphique;

int getX(struct ObjetGraphique* this) {
    return this->x;
}

int getY(struct ObjetGraphique* this) {
    return this->y;
}

void setX(int inX, struct ObjetGraphique* this) {
    this->x = inX;
}

void setY(int inY, struct ObjetGraphique* this) {
    this->y = inY;
}

int GetNbObjetGraphique(void) {
    return LeMetaObjetGraphique.NbObjetGraphique;
}

void ConstruireObjetGraphique(struct ObjetGraphique* this) {
    this->myClass = &LeMetaObjetGraphique;
    this->x = 0;
    this->y = 0;

    LeMetaObjetGraphique.NbObjetGraphique++;
}

void initMetaObjetGraphique(void) {
    LeMetaObjetGraphique.NbObjetGraphique = 0;

    // Methodes d'instances
    LeMetaObjetGraphique.getX = getX;   
    LeMetaObjetGraphique.getY = getY;
    LeMetaObjetGraphique.setX = setX;
    LeMetaObjetGraphique.setY = setY;

    // Methode de classe
    LeMetaObjetGraphique.GetNbObjetGraphique = GetNbObjetGraphique;

    // Constructeur
    LeMetaObjetGraphique.ConstructeurObjetGraphique = ConstruireObjetGraphique;
}


int main(void) {
    initMetaObjetGraphique();

    // Verification de NbObj
    printf("Nombre = %d\n", LeMetaObjetGraphique.GetNbObjetGraphique());

    struct ObjetGraphique obj1;

    // Methode de classe
    printf("Nombre = %d\n", LeMetaObjetGraphique.GetNbObjetGraphique());

    LeMetaObjetGraphique.ConstructeurObjetGraphique(&obj1);
    // Getter
    printf("x = %d\n", obj1.myClass->getX(&obj1));
    printf("y = %d\n", obj1.myClass->getY(&obj1));

    // Setter
    obj1.myClass->setX(10, &obj1);
    obj1.myClass->setY(20, &obj1);

    printf("new x = %d\n", obj1.myClass->getX(&obj1));
    printf("new y = %d\n", obj1.myClass->getY(&obj1));



    struct ObjetGraphique obj2;
    printf("Nombre = %d\n", LeMetaObjetGraphique.GetNbObjetGraphique());

    return 0;
}

// affecter les methodes a la meta-classe metaObj.afficher = afficher;