#include <stdio.h>
#include <stdlib.h>

typedef enum { FAUX = 0, VRAI = 1 } bool;

#define DECLARER_PILE(TYPE) \
typedef struct Pile##TYPE Pile##TYPE##_t; \
typedef struct MetaPile##TYPE MetaPile##TYPE##_t; \
\
struct Pile##TYPE { \
    TYPE* pile; \
    TYPE* top; \
    size_t tailleMax; \
    MetaPile##TYPE##_t* myClass; \
}; \
\
struct MetaPile##TYPE { \
    void (*Construire)(Pile##TYPE##_t*, size_t); \
    void (*Detruire)(Pile##TYPE##_t*); \
    void (*empiler)(TYPE, Pile##TYPE##_t*); \
    TYPE (*depiler)(Pile##TYPE##_t*); \
    TYPE (*sommet)(Pile##TYPE##_t*); \
    bool (*estVide)(Pile##TYPE##_t*); \
}; \
\
void Construire##TYPE(Pile##TYPE##_t*, size_t); \
void Detruire##TYPE(Pile##TYPE##_t*); \
void empiler##TYPE(TYPE, Pile##TYPE##_t*); \
TYPE depiler##TYPE(Pile##TYPE##_t*); \
TYPE sommet##TYPE(Pile##TYPE##_t*); \
bool estVide##TYPE(Pile##TYPE##_t*); \
extern MetaPile##TYPE##_t LaMetaPile##TYPE;


#define IMPLEMENTER_PILE(TYPE) \
void Construire##TYPE(Pile##TYPE##_t* this, size_t taille) { \
    if (taille == 0 || taille > ((size_t)-1) / sizeof(TYPE)) { \
        fprintf(stderr, "Taille invalide\n"); \
        exit(EXIT_FAILURE); \
    } \
    this->pile = malloc(taille * sizeof(TYPE)); \
    if (this->pile == NULL) { \
        fprintf(stderr, "Erreur malloc\n"); \
        exit(EXIT_FAILURE); \
    } \
    this->tailleMax = taille; \
    this->top = NULL; \
    this->myClass = &LaMetaPile##TYPE; \
} \
\
void Detruire##TYPE(Pile##TYPE##_t* this) { \
    free(this->pile); \
    this->pile = NULL; \
    this->top = NULL; \
    this->tailleMax = 0; \
    this->myClass = NULL; \
} \
\
bool estVide##TYPE(Pile##TYPE##_t* this) { \
    return this->top == NULL ? VRAI : FAUX; \
} \
\
void empiler##TYPE(TYPE valeur, Pile##TYPE##_t* this) { \
    if (this->top != NULL && \
        (size_t)(this->top - this->pile) + 1 >= this->tailleMax) { \
        fprintf(stderr, "Pile pleine\n"); \
        exit(EXIT_FAILURE); \
    } \
    if (this->top == NULL) { \
        this->top = this->pile; \
    } else { \
        this->top++; \
    } \
    *(this->top) = valeur; \
} \
\
TYPE sommet##TYPE(Pile##TYPE##_t* this) { \
    if (estVide##TYPE(this)) { \
        fprintf(stderr, "Pile vide\n"); \
        exit(EXIT_FAILURE); \
    } \
    return *(this->top); \
} \
\
TYPE depiler##TYPE(Pile##TYPE##_t* this) { \
    TYPE valeur = sommet##TYPE(this); \
    if (this->top == this->pile) { \
        this->top = NULL; \
    } else { \
        this->top--; \
    } \
    return valeur; \
} \
\
MetaPile##TYPE##_t LaMetaPile##TYPE = { \
    Construire##TYPE, \
    Detruire##TYPE, \
    empiler##TYPE, \
    depiler##TYPE, \
    sommet##TYPE, \
    estVide##TYPE \
};


DECLARER_PILE(int)
DECLARER_PILE(float)

IMPLEMENTER_PILE(int)
IMPLEMENTER_PILE(float)


int main(void)
{
    Pileint_t pi;
    Pilefloat_t pf;
    // Pile d'entier
    LaMetaPileint.Construire(&pi, 2);

    pi.myClass->empiler(5, &pi);
    pi.myClass->empiler(10, &pi);

    printf("Sommet int : %d\n",
           pi.myClass->sommet(&pi));

    printf("Depiler int : %d\n",
           pi.myClass->depiler(&pi));

    printf("Depiler int : %d\n",
           pi.myClass->depiler(&pi));

    printf("Pile vide : %d\n",
           pi.myClass->estVide(&pi));

    LaMetaPileint.Detruire(&pi);

    // Pile de float
    LaMetaPilefloat.Construire(&pf, 3);

    pf.myClass->empiler(1.5f, &pf);
    pf.myClass->empiler(2.5f, &pf);

    printf("Sommet float : %.2f\n",
           pf.myClass->sommet(&pf));

    printf("Depiler float : %.2f\n",
           pf.myClass->depiler(&pf));

    LaMetaPilefloat.Detruire(&pf);

    return 0;
}
