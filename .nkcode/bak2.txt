#ifndef REGLE_H
#define REGLE_H

#include<string>
#include<vector>

//enum class EtatFeu {ROUGE, VERT};
//enum class ModeJeu{SOLO, A_TROIS};
enum EtatPassager {EN_ATTENTE, DANS_TAXI, DEPOSE, PARTI};

struct Position {
    double x=0;
    double y=0;
    double distanceVers(const Position& autre)const;
};

class Ville {
private:
    std::string nom;
    std::vector<std::string>noms;
    std::vector<int>posX;
    std::vector<int>posY;
    int lieuDepart;
    
public:
    Ville (std::string nom);
    
    void ajouterLieu(std::string nomLieu, int s, int y);
    void setDepart(int index);
    
    int getDepart()const;
    int getNombreLieux()const;
    std::string getNomLieu(int index)const;
    int distance(int lieuA, int lieuB) const;
};

class Passager{
private:
    
    int destination;
    int prixPropose;
    int patience;
    bool depot;
    EtatPassager etat;
    
public:
    Passager(std::string nom, int destination, int prixPropose, int patience, bool depot);
    
    bool accepterPrix(int prixDemande);
    void attendre();
    bool veutPartir() const;
    int prixAPayer(int prixConvenu, bool tropLong) const;
    
    std::string getNom() const;
    int getDestination()const;
    int getPrixPropose()const;
    bool estDepot()const;
    EtatPassager getEtat()const;
    void setEtat(EtatPassager nouvelEtat);
};

class Taxi{
private:
    int carburant;
    int argent;
    int versementJournalier;
    bool versementFait;
    int capacite;
    std::vector<Passager> passagers;
    
public: 
    Taxi(int  carburant, int versementJournalier);
    
    bool peutPrendre(const Passager& p) const;
    bool embarquer(const Passager& p);
    bool deposer(int index, int prixPaye);
    
    void rouler(int distance);
    bool enPanne() const;
    
    bool faireVersement();
    int getBenefice() const;
    
    int getNombrePassager() const;
    void afficherPassagers() const;
    int getCarburant() const;
    int getArgent() const;
    
    };
    
    #endif