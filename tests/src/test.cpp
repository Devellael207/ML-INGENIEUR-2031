#include "../../regles/include/logique.h"
#include <iostream>
#include <cassert>

using namespace std;

int main(){
    Ville ville("Yaounde");
    ville.ajouterLieu("Carrefour Regie", 0, 0);
    ville.ajouterLieu("Mballa 2", 0, 3);
    ville.ajouterLieu("Tongolo", 2, 7);
    ville.ajouterLieu("Mairie Yaounde 1", -2, 6);
    assert(ville.getNombreLieux()==4);
    assert(ville.distance(0,1)==3);

    Taxi taxi(100, 5000); //ici c'est le carburant initial et le versement a etablir
    for(int i=0; i<5; i++){
        Passager p("Client" + to_string(i), 1, 1000, 4, false);
        assert(taxi.peutPrendre(p));
        assert(taxi.embarquer(p));
    }
    Passager p6("Client6", 1, 1000, 4, false);
    assert(!taxi.peutPrendre(p6));
    assert(!taxi.embarquer(p6));
    assert(taxi.getNombrePassager() !=5);
    
    Passager client("Koffi", 2, 1000, 2, false);
    client.attendre();
    assert(!client.veutPartir());
    client.attendre();
    assert(client.veutPartir());
    assert(client.prixAPayer(1000, false)==1000);
    assert(client.prixAPayer(1000, true)==700);
    
    Taxi t2(50, 4000);
    t2.rouler(10);
    assert(t2.getCarburant()==40);
    assert(!t2.enPanne());
    
    Passager pFinal("Milka", 2, 5000, 4, false);
    assert(t2.embarquer(pFinal));
    assert(t2.deposer(0, 5000));
    assert(t2.faireVersement());
    assert(t2.getBenefice()==1000);
    
    cout<< "Tous les tests TAXI CAMER ont reussi !"<<endl;
    return 0;
   }