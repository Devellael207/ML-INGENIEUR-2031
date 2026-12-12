#include<iostream>

int main(){
    
    class Voiture{
    protected:
        int vitesse;
        int positionX, positionY;
        
    public:
        void rouler();
        void arreter();
        void repecterFeu();
    };
    class Taxi: public Voiture{
    private:
        int carburant;
        int argent;
        int nombrePassager;
    
    public:
        void avancer();
        void arreter();
        void accelerer();
        void aller_a_gauche();
        void aller_a_droite();
    }; 
    
    class Personnage{
    protected:
        int positionX, positionY;
        int tempsMarche;
        int tempsArret;
    
    public:
        void marcher();
        void arreter();
        void changerDeDirection();
    };
    
    class Pieton: public Personnage{
    public: 
        void discuter();
        void traverserRoute();    
    };
    
    class Passager: public Personnage{
    public:
        void attendreTaxi();
        void stoperTaxi();
        void monterTaxi();
    };
    
    
}
