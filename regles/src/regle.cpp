#include "../include/logique.h"
#include<iostream>
#include<cmath>

using namespace std;

double Position::distanceVers(const Position& autre) const {
    double dx=x-autre.x;
    double dy=y-autre.y;
    
    return sqrt(dx*dx+dy*dy);
}

Ville::Ville(string nom){
    this->nom=nom;
    lieuDepart=0;
}

void Ville::ajouterLieu(string nomLieu, int x, int y){
    noms.push_back(nomLieu);
    posX.push_back(x);
    posY.push_back(y);
}

void Ville::setDepart(int index){
    lieuDepart=index;
}

int Ville::getDepart() const{
    return lieuDepart;
}

int Ville::getNombreLieux() const{
    return noms.size();
}

string Ville::getNomLieu(int index) const{
    return noms[index];
}

int Ville::distance(int lieuA,int lieuB) const{
    int dx=posX[lieuA]-posX[lieuB];
    int dy=posY[lieuA]-posY[lieuB];
    
    return sqrt(dx*dx+dy*dy);
}

Passager::Passager(string nom, int destination, int prixPropose, int patience, bool depot){
    this->nom=nom;
    this->destination=destination;
    this->prixPropose=prixPropose;
    this->patience=4;
    this->depot=depot;
    this->tempsTrajet=20;
    
    etat=EN_ATTENTE;
}

bool Passager::accepterPrix(int prixDemande){
    return prixDemande >= prixPropose;
}

EtatPassager Passager::getEtat() const{
    return etat;
}

void Passager::attendre(){
    if(patience>0){
        patience--;
        etat= PARTI;
    }
}

int Passager::diminuerTempsTrajet(){
    if(tempsTrajet>0){
        tempsTrajet--;
    }
    
    return tempsTrajet;
}

bool Passager::veutPartir()const{
    return patience<=0;
}

int Passager::prixAPayer(int prixConvenu, bool tropLong)const{
    if(tropLong){
        return 0;
    }
    
    return prixConvenu;
}

string Passager::getNom()const{
    return nom;
}

int Passager::getDestination()const{
    return destination;
}

int Passager::getPrixPropose()const{
    return prixPropose;
}

bool Passager::estDepot()const{
    return depot;
}

void Passager::setEtat(EtatPassager nouvelEtat){
    etat=nouvelEtat;
}

Taxi::Taxi(int carburant, int versementJournalier){
    this->carburant=carburant;
    this->versementJournalier=versementJournalier;
    
    argent=0;
    capacite=1;
    versementFait=false;
}

bool Taxi::peutPrendre(const Passager& p)const{
    return passagers.size()<capacite && carburant>0 && p.getEtat()==EN_ATTENTE;
}

bool Taxi::embarquer(const Passager& p){
    if(peutPrendre(p)){
        Passager nouveau=p;
        nouveau.setEtat(DANS_TAXI);
        passagers.push_back(nouveau);
        
        return true;
    }
    
    return false;
}

bool Taxi::deposer(int index, int prixPaye){
    if(index<0||index>=passagers.size()){
        return false;
    }
    
    argent +=prixPaye;
    passagers.erase(passagers.begin()+index);
    
    return true;
}

void Taxi::rouler(int distance){
    carburant-=distance;
    
    if(carburant<0){
        carburant=0;
    }
}

bool Taxi::enPanne()const{
    return carburant<=0;
}

bool Taxi::faireVersement(){
    if(argent>=versementJournalier &&! versementFait){
        argent-=versementJournalier;
        versementFait=true;
        
        return true;
    }
    
    return false;
}

int Taxi::getBenefice()const{
    return argent;
}

int Taxi::getNombrePassager()const{
    return passagers.size();
}

void Taxi::afficherPassagers()const{
    cout<<"Nombre de Passagers :"<< passagers.size()<<endl;
}

int Taxi::getCarburant()const{
    return carburant;
}

int Taxi::getArgent()const{
    return argent;

    Trajet::Trajet (Position dep , Position dest , int prix)
        : depart(dep), destination(dest), tarif(prix), termine(false) {
    }

    void Trajet::marquerTermine() {
        termine = true;
    }

    bool Trajet::estTermine() const {
        return termine;
    }

    Position Trajet::getDepart() const {
        return depart;
    }

    Position Trajet::getDestination() const {
        return destination;
    }

    int Trajet::getTarif() const {
        return tarif;
    }

Partie::Partie(int carburantInitial, int versementJournalier, int nbTours)
    : taxi(carburantInitial, versementJournalier), toursRestants(nbTours), enCours(true) {
}

void Partie::avancerTour() {
    if (!enCours) {
        return;
    }

    if (toursRestants > 0) {
        toursRestants -= 1;
    }

    if (toursRestants <= 0 || taxi.enPanne()) {
        enCours = false;
    }
}

bool Partie::estEnCours() const {
    return enCours;
}

Taxi& Partie::getTaxi() {
    return taxi;
}

}